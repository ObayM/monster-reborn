#include "../decomp.h"

/* converts an IEEE-754 double to an x87 80-bit extended-precision value */
GAME_FN(0x5cd438, CDECLCALL, uint8_t *, Float_DoubleToExtended, (uint8_t *out, uint8_t *in)) {
    uint16_t highWord = FIELD(uint16_t, in, 6);
    uint32_t sign = highWord & 0x8000;
    uint32_t exponent = (highWord >> 4) & 0x7ff;
    uint32_t mantissaHigh = FIELD(uint32_t, in, 4) & 0xfffff;
    uint32_t mantissaLow = FIELD(uint32_t, in, 0);
    uint32_t hiddenBit = 0x80000000;
    uint32_t outExponent;

    if (exponent == 0) {
        if (mantissaHigh == 0 && mantissaLow == 0) {
            FIELD(uint32_t, out, 4) = 0;
            FIELD(uint32_t, out, 0) = 0;
            FIELD(uint16_t, out, 8) = 0;
            return out;
        }
        outExponent = exponent + 0x3c01;
        hiddenBit = 0;
    } else if (exponent == 0x7ff) {
        outExponent = 0x7fff;
    } else {
        outExponent = exponent + 0x3c00;
    }

    uint32_t mant = (mantissaLow >> 21) | (mantissaHigh << 11) | hiddenBit;
    FIELD(uint32_t, out, 4) = mant;
    FIELD(uint32_t, out, 0) = mantissaLow << 11;

    while ((mant & 0x80000000) == 0) {
        uint32_t low = FIELD(uint32_t, out, 0);
        mant = (mant << 1) | (low >> 31);
        low <<= 1;
        FIELD(uint32_t, out, 0) = low;
        FIELD(uint32_t, out, 4) = mant;
        outExponent -= 1;
    }

    FIELD(uint16_t, out, 8) = (uint16_t)(sign | outExponent);
    return out;
}
