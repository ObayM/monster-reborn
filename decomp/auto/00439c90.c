#include "../decomp.h"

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
