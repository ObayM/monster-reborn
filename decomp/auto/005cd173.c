#include "../pixels.h"

/* Converts a 12-byte extended-format value into packed 32- or 64-bit float bits using the supplied format descriptor. */
GAME_FN(0x5cd173, CDECLCALL, uint32_t, ExtFloat_Convert, (uint8_t *src, uint32_t *out, uint8_t *cfg)) {
    uint32_t expWord;
    uint32_t signMask;
    int32_t exponent;
    uint32_t *mant = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    uint32_t *saved = (uint32_t *)((uint8_t *)guest_frame() + 0x0c);
    uint32_t expBits;
    uint32_t result;
    uint32_t maxExp;
    uint32_t roundAt;
    uint32_t diff;
    uint32_t drop;
    uint32_t shift;
    uint32_t width;
    uint32_t packed;
    uint32_t signBit;
    uint32_t topWord;

    expWord = FIELD(uint16_t, src, 0x0a);
    signMask = expWord & 0x8000u;
    exponent = (int32_t)(expWord & 0x7fffu) - 0x3fff;

    mant[0] = FIELD(uint32_t, src, 0x06);
    mant[1] = FIELD(uint32_t, src, 0x02);
    topWord = FIELD(uint16_t, src, 0x00);
    mant[2] = topWord << 16;

    if (exponent == -0x3fff) {
        expBits = 0u;
        if (CALL(Mantissa_IsZero, mant) != 0u) {
            result = 0u;
            goto pack;
        }
        CALL(Mantissa_Zero, mant);
        result = 2u;
        goto pack;
    }

    CALL(Mantissa_Copy, saved, mant);

    if (CALL(Mantissa_RoundAt, mant, FIELD(uint32_t, cfg, 0x08)) != 0u) {
        exponent = exponent + 1;
    }

    maxExp = FIELD(uint32_t, cfg, 0x04);
    roundAt = FIELD(uint32_t, cfg, 0x08);
    diff = maxExp - roundAt;

    if (exponent < (int32_t)diff) {
        CALL(Mantissa_Zero, mant);
        expBits = 0u;
        result = 2u;
        goto pack;
    }

    if (exponent > (int32_t)maxExp) {
        if (exponent < (int32_t)FIELD(uint32_t, cfg, 0x00)) {
            drop = FIELD(uint32_t, cfg, 0x0c);
            expBits = FIELD(uint32_t, cfg, 0x14);
            mant[0] &= 0x7fffffffu;
            expBits = expBits + (uint32_t)exponent;
            CALL(Mantissa_ShiftRight, mant, drop);
            result = 0u;
            goto pack;
        } else {
            CALL(Mantissa_Zero, mant);
            drop = FIELD(uint32_t, cfg, 0x0c);
            mant[0] |= 0x80000000u;
            CALL(Mantissa_ShiftRight, mant, drop);
            expBits = FIELD(uint32_t, cfg, 0x14);
            expBits = expBits + FIELD(uint32_t, cfg, 0x00);
            result = 1u;
            goto pack;
        }
    }

    expBits = maxExp - (uint32_t)exponent;
    CALL(Mantissa_Copy, mant, saved);
    CALL(Mantissa_ShiftRight, mant, expBits);
    CALL(Mantissa_RoundAt, mant, FIELD(uint32_t, cfg, 0x08));
    CALL(Mantissa_ShiftRight, mant, FIELD(uint32_t, cfg, 0x0c) + 1u);
    expBits = 0u;
    result = 2u;

pack:
    shift = (31u - FIELD(uint32_t, cfg, 0x0c)) & 31u;
    width = FIELD(uint32_t, cfg, 0x10);
    signBit = (signMask != 0u) ? 0x80000000u : 0u;
    packed = (expBits << shift) | signBit | mant[0];

    if (width == 0x40u) {
        out[1] = packed;
        out[0] = mant[1];
    } else if (width == 0x20u) {
        out[0] = packed;
    }

    return result;
}
