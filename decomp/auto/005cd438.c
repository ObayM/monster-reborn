#include "../decomp.h"

/* the two halves of an IEEE-754 double, little-endian */
typedef struct DoubleBits {
    uint32_t low;
    uint32_t high;      /* low 20 bits mantissa, then 11-bit exponent, then the sign */
} DoubleBits;

/* an x87 80-bit extended value: 64-bit mantissa, then sign and 15-bit exponent */
typedef struct ExtendedBits {
    uint32_t mantissaLow;
    uint32_t mantissaHigh;
    uint16_t signExponent;
} ExtendedBits;

/* converts an IEEE-754 double to an x87 80-bit extended-precision value */
GAME_FN(0x5cd438, CDECLCALL, uint8_t *, Float_DoubleToExtended, (uint8_t *out, uint8_t *in)) {
    DoubleBits *from = (DoubleBits *)in;
    ExtendedBits *to = (ExtendedBits *)out;

    uint16_t top = (uint16_t)(from->high >> 16);
    uint32_t sign = top & 0x8000;
    uint32_t exponent = (top >> 4) & 0x7ff;
    uint32_t mantissaHigh = from->high & 0xfffff;
    uint32_t mantissaLow = from->low;
    uint32_t integerBit = 0x80000000;
    uint32_t outExponent;

    if (exponent == 0) {
        if (mantissaHigh == 0 && mantissaLow == 0) {
            to->mantissaHigh = 0;
            to->mantissaLow = 0;
            to->signExponent = 0;
            return out;
        }
        outExponent = exponent + 0x3c01;   /* denormal: there is no implicit bit */
        integerBit = 0;
    } else if (exponent == 0x7ff) {
        outExponent = 0x7fff;              /* infinity or NaN */
    } else {
        outExponent = exponent + 0x3c00;
    }

    uint32_t mant = (mantissaLow >> 21) | (mantissaHigh << 11) | integerBit;
    to->mantissaHigh = mant;
    to->mantissaLow = mantissaLow << 11;

    while ((mant & 0x80000000) == 0) {
        uint32_t low = to->mantissaLow;
        mant = (mant << 1) | (low >> 31);
        low <<= 1;
        to->mantissaLow = low;
        to->mantissaHigh = mant;
        outExponent -= 1;
    }

    to->signExponent = (uint16_t)(sign | outExponent);
    return out;
}
