#include "../decomp.h"

/* Converts a 12-byte extended-format value into packed 32- or 64-bit float bits using the supplied format descriptor. */
GAME_FN(0x5cd173, CDECLCALL, uint32_t, ExtFloat_Convert, (uint8_t *src, uint32_t *out, uint8_t *cfg)) {
    uint32_t signWord;
    uint32_t signMask;
    int32_t ebx;
    uint32_t *mant = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    uint32_t *saved = (uint32_t *)((uint8_t *)guest_frame() + 0x0c);
    uint32_t esi;
    uint32_t ret;
    uint32_t f4;
    uint32_t f8;
    uint32_t diff;
    uint32_t f3;
    uint32_t shift;
    uint32_t width;
    uint32_t packed;
    uint32_t signBit;
    uint32_t highWord;

    signWord = FIELD(uint16_t, src, 0x0a);
    signMask = signWord & 0x8000u;
    ebx = (int32_t)(signWord & 0x7fffu) - 0x3fff;

    mant[0] = FIELD(uint32_t, src, 0x06);
    mant[1] = FIELD(uint32_t, src, 0x02);
    highWord = FIELD(uint16_t, src, 0x00);
    mant[2] = highWord << 16;

    if (ebx == -0x3fff) {
        esi = 0u;
        if (CALL(Triple_IsAllZero, mant) != 0u) {
            ret = 0u;
            goto pack;
        }
        CALL(ZeroTriple_5cd0bf, mant);
        ret = 2u;
        goto pack;
    }

    CALL(MemCopy3Dwords_5cd0a4, saved, mant);

    if (CALL(Bitmap_ClearAt, mant, FIELD(uint32_t, cfg, 0x08)) != 0u) {
        ebx = ebx + 1;
    }

    f4 = FIELD(uint32_t, cfg, 0x04);
    f8 = FIELD(uint32_t, cfg, 0x08);
    diff = f4 - f8;

    if (ebx < (int32_t)diff) {
        CALL(ZeroTriple_5cd0bf, mant);
        esi = 0u;
        ret = 2u;
        goto pack;
    }

    if (ebx > (int32_t)f4) {
        if (ebx < (int32_t)FIELD(uint32_t, cfg, 0x00)) {
            f3 = FIELD(uint32_t, cfg, 0x0c);
            esi = FIELD(uint32_t, cfg, 0x14);
            mant[0] &= 0x7fffffffu;
            esi = esi + (uint32_t)ebx;
            CALL(ShiftRight_5cd0e6, mant, f3);
            ret = 0u;
            goto pack;
        } else {
            CALL(ZeroTriple_5cd0bf, mant);
            f3 = FIELD(uint32_t, cfg, 0x0c);
            mant[0] |= 0x80000000u;
            CALL(ShiftRight_5cd0e6, mant, f3);
            esi = FIELD(uint32_t, cfg, 0x14);
            esi = esi + FIELD(uint32_t, cfg, 0x00);
            ret = 1u;
            goto pack;
        }
    }

    esi = f4 - (uint32_t)ebx;
    CALL(MemCopy3Dwords_5cd0a4, mant, saved);
    CALL(ShiftRight_5cd0e6, mant, esi);
    CALL(Bitmap_ClearAt, mant, FIELD(uint32_t, cfg, 0x08));
    CALL(ShiftRight_5cd0e6, mant, FIELD(uint32_t, cfg, 0x0c) + 1u);
    esi = 0u;
    ret = 2u;

pack:
    shift = (31u - FIELD(uint32_t, cfg, 0x0c)) & 31u;
    width = FIELD(uint32_t, cfg, 0x10);
    signBit = (signMask != 0u) ? 0x80000000u : 0u;
    packed = (esi << shift) | signBit | mant[0];

    if (width == 0x40u) {
        out[1] = packed;
        out[0] = mant[1];
    } else if (width == 0x20u) {
        out[0] = packed;
    }

    return ret;
}
