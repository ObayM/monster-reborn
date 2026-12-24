#include "../decomp.h"

/* converts an IEEE-754 double to an x87 80-bit extended-precision value */
GAME_FN(0x5cd438, CDECLCALL, uint8_t *, DoubleToExtended_5cd438, (uint8_t *out, uint8_t *in)) {
    uint16_t highWord = FIELD(uint16_t, in, 6);
    uint32_t sign = (uint32_t)(highWord & 0x8000u);
    uint32_t exponent = ((uint32_t)highWord >> 4) & 0x7ffu;
    uint32_t highMantissa = FIELD(uint32_t, in, 4) & 0xfffffu;
    uint32_t lowMantissa = FIELD(uint32_t, in, 0);
    uint32_t hiddenBit = 0x80000000u;
    uint32_t outExponent;
    uint32_t combined;

    if (exponent == 0) {
        if (highMantissa == 0 && lowMantissa == 0) {
            FIELD(uint32_t, out, 4) = 0;
            FIELD(uint32_t, out, 0) = 0;
            FIELD(uint16_t, out, 8) = 0;
            return out;
        }
        outExponent = exponent + 0x3c01u;
        hiddenBit = 0;
    } else if (exponent == 0x7ffu) {
        outExponent = 0x7fffu;
    } else {
        outExponent = exponent + 0x3c00u;
    }

    combined = (lowMantissa >> 21) | (highMantissa << 11) | hiddenBit;
    FIELD(uint32_t, out, 4) = combined;
    FIELD(uint32_t, out, 0) = lowMantissa << 11;

    while ((combined & 0x80000000u) == 0) {
        uint32_t oldLow = FIELD(uint32_t, out, 0);
        uint32_t newHigh = (combined << 1) | (oldLow >> 31);
        uint32_t newLow = oldLow << 1;
        FIELD(uint32_t, out, 0) = newLow;
        FIELD(uint32_t, out, 4) = newHigh;
        outExponent -= 1;
        combined = newHigh;
    }

    FIELD(uint16_t, out, 8) = (uint16_t)(sign | outExponent);
    return out;
}
