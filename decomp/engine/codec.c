/* 9-bit packing with modular power and checksum */
#include "../decomp.h"

GAME_EMPTY_INIT(0x439bd0, Codec_StaticInit)

/* modular exponentiation: (base & 0xffff) ^ (exp & 0xffff) mod (mod & 0xffff), square-and-multiply from the top set bit */
GAME_FN(0x439c00, STDCALL, uint32_t, Codec_ModPow16, (uint32_t base, uint32_t exp, uint32_t mod)) {
    uint32_t exponent = exp & 0xffff;
    if (exponent == 0) return 1;
    int32_t bit = 0x1f;
    do {
        bit--;
    } while (((exponent >> (bit & 31)) & 1) == 0);
    uint32_t result = 1;
    if (bit < 0) return exp;
    uint32_t modulus = mod & 0xffff;
    do {
        uint32_t factor = ((exponent >> (bit & 31)) & 1) ? base & 0xffff : 1;
        result = factor * result * result % modulus;
        bit--;
    } while (bit >= 0);
    return result;
}

/* packs bits from a byte stream into 9-byte groups, 8 source bytes per group, via a per-byte lookup call */
GAME_FN(0x439c90, THISCALL, void, Codec_Pack9Bit, (uint32_t self, uint8_t *src, uint32_t count, uint8_t *dst, uint32_t exp, uint32_t mod)) {
    uint32_t group = 0;
    count &= 0xffff;
    if (count == 0) return;
    do {
        uint8_t n;
        uint8_t *out;
        if ((int32_t)(group * 8 + 8) < (int32_t)count) {
            n = 8;
        } else {
            n = (uint8_t)((uint8_t)count - (uint8_t)((uint8_t)group << 3));
        }
        out = dst + group * 9;
        *(uint32_t *)out = 0;
        *(uint32_t *)(out + 4) = 0;
        out[8] = 0;
        if (n != 0) {
            uint32_t bit = 0;
            uint32_t left = n;
            do {
                uint32_t value;
                CALL_THIS(AT_Codec_ModPow16, self, (uint32_t)*src, exp, mod);
                value = CALL_THIS(AT_Codec_ModPow16, self, (uint32_t)*src, exp, mod);
                src++;
                value <<= (bit & 31);
                out[0] = (uint8_t)(out[0] | (uint8_t)value);
                out[1] = (uint8_t)(out[1] | (uint8_t)(value >> 8));
                bit++;
                out++;
                left--;
            } while (left != 0);
        }
        group = (group + 1) & 0xffff;
    } while ((int32_t)(group * 8) < (int32_t)count);
}

/* unpacks count 9-bit values (8 of them share 9 bytes) and gives each to Codec_ModPow16 */
GAME_FN(0x439d80, THISCALL, uint32_t, Codec_Unpack9Bit, (void *self, const uint8_t *from, uint32_t count, uint8_t *to, uint32_t exp, uint32_t mod)) {
    uint16_t group;

    for (group = 0; group * 8 < (int32_t)(count & 0xffff); group++) {
        int32_t n = (count & 0xffff) - group * 8;
        for (int i = 0; i < (n > 8 ? 8 : n); i++) {
            const uint8_t *p = from + group * 9 + i;
            uint32_t bits = ((p[1] << 8 | p[0]) & (0x1ff << i)) >> i;
            *to++ = (uint8_t)CALL_THIS(AT_Codec_ModPow16, self, bits, exp, mod);
        }
    }
    return group;
}

/* computes four 4-byte-stride additive checksum bytes over a buffer and stores their negations in buf[0..3] */
GAME_FN(0x439e50, STDCALL, void, Codec_WriteChecksum, (uint8_t *buf, uint32_t len)) {
    uint8_t *end = buf + len;
    uint8_t *p;
    uint8_t s0 = 0x7d, s1 = 0x13, s2 = 0x8a, s3 = 0xbb;

    for (p = buf + 4; (uintptr_t)p < (uintptr_t)end; p += 4)
        s0 = (uint8_t)(s0 + *p);
    for (p = buf + 5; (uintptr_t)p < (uintptr_t)end; p += 4)
        s1 = (uint8_t)(s1 + *p);
    for (p = buf + 6; (uintptr_t)p < (uintptr_t)end; p += 4)
        s2 = (uint8_t)(s2 + *p);
    for (p = buf + 7; (uintptr_t)p < (uintptr_t)end; p += 4)
        s3 = (uint8_t)(s3 + *p);

    buf[0] = (uint8_t)(~s0 + 1);
    buf[1] = (uint8_t)(~s1 + 1);
    buf[2] = (uint8_t)(~s2 + 1);
    buf[3] = (uint8_t)(~s3 + 1);
}

/* checks the four check bytes at the start of a block; 0 is right */
GAME_FN(0x439ef0, STDCALL, uint32_t, Codec_VerifyChecksum, (const uint8_t *block, uint32_t size)) {
    static const uint8_t start[4] = { 0x7d, 0x13, 0x8a, 0xbb };

    for (int i = 0; i < 4; i++) {
        uint8_t sum = start[i];
        for (const uint8_t *p = block + 4 + i; p < block + size; p += 4) sum += *p;
        if (block[i] != (uint8_t)-sum) return 1;
    }
    return 0;
}

/* packs data via Codec_Pack9Bit, then writes the checksum in front of it */
GAME_FN(0x439fb0, THISCALL, uint32_t, Codec_PackWithChecksum, (uint32_t self, uint32_t src, uint32_t count, uint32_t dst)) {
    CALL(Codec_Pack9Bit, self, src, count, dst + 4, 5, 0x12b);
    return CALL(Codec_WriteChecksum, dst, count);
}

/* checks p1/p2 via Codec_VerifyChecksum; on failure records an error with Codec_Unpack9Bit and returns 0 */
GAME_FN(0x439ff0, THISCALL, uint32_t, Codec_VerifyAndUnpack, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t ok = CALL_THIS(AT_Codec_VerifyChecksum, self, p1, p2);
    if (ok == 0) {
        CALL(Codec_Unpack9Bit, self, p1 + 4, p2, p3, 0x35, 0x12b);
        ok = 0;
    }
    return ok;
}
