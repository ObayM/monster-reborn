/* Extended floats to double and float */
#include "../pixels.h"

/* tests that no earlier (per the mask) bits in the word and no bits in the following words are set */
GAME_FN(0x5ccf79, CDECLCALL, uint32_t, Mantissa_IsTailZero, (uint32_t *bits, int32_t index)) {
    int32_t word = index / 32;
    int32_t bit = index % 32;
    uint32_t mask = ~(0xffffffffu << ((31 - bit) & 31));

    if ((bits[word] & mask) != 0)
        return 0;

    for (int32_t i = word + 1; i < 3; i++) {
        if (bits[i] != 0)
            return 0;
    }
    return 1;
}

/* sets the bit at `bit` and, while each step carries, bit 0 of every lower word */
GAME_FN(0x5ccfc2, CDECLCALL, uint32_t, Mantissa_IncrementAt, (uint32_t *base, int32_t bit)) {
    int32_t quot = bit / 32;
    int32_t rem = bit % 32;
    uint32_t *word = (uint32_t *)((uint8_t *)base + quot * 4);
    uint32_t mask = 1u << ((31 - rem) & 31);
    uint32_t carry = CALL(UInt96_AddWord, *word, mask, word);
    int32_t i = quot - 1;

    if (i >= 0) {
        word = (uint32_t *)((uint8_t *)base + i * 4);
        for (;;) {
            if (carry == 0) {
                return carry;
            }
            carry = CALL(UInt96_AddWord, *word, 1u, word);
            i--;
            word = (uint32_t *)((uint8_t *)word - 4);
            if (i < 0) {
                break;
            }
        }
    }
    return carry;
}

/* bitmap helper: tests bit `index`, rounds the value up through it when it was set, then clears it and the trailing words */
GAME_FN(0x5cd018, CDECLCALL, uint32_t, Mantissa_RoundAt, (uint32_t *bits, int32_t index)) {
    uint32_t result = 0;
    int32_t word_index = index / 32;
    int32_t bit = index % 32;
    int32_t shift = 31 - bit;
    uint32_t *word = &bits[word_index];
    uint32_t mask = 1u << (shift & 31);

    if ((*word & mask) != 0) {
        if (CALL(Mantissa_IsTailZero, bits, index + 1) == 0) {
            result = CALL(Mantissa_IncrementAt, bits, index - 1);
        }
    }
    *word &= 0xffffffffu << (shift & 31);

    if (word_index + 1 < 3) {
        uint32_t *rest = &bits[word_index + 1];
        for (int32_t count = 3 - (word_index + 1); count != 0; --count) {
            *rest++ = 0;
        }
    }
    return result;
}

/* copies 12 bytes (3 dwords) from src to dst */
GAME_FN(0x5cd0a4, CDECLCALL, void, Mantissa_Copy, (uint32_t *dst, const uint32_t *src)) {
    for (int32_t i = 0; i < 3; ++i) {
        dst[i] = src[i];
    }
}

/* zeroes three consecutive dwords */
GAME_FN(0x5cd0bf, CDECLCALL, void, Mantissa_Zero, (uint32_t *p)) {
    for (int32_t i = 0; i < 3; ++i) {
        p[i] = 0;
    }
}

/* returns 1 if the three dwords at p are all zero, else 0 */
GAME_FN(0x5cd0cb, CDECLCALL, uint32_t, Mantissa_IsZero, (const uint32_t *p)) {
    for (int32_t i = 0; i < 3; ++i) {
        if (p[i] != 0) return 0;
    }
    return 1;
}

/* Shifts a 96-bit value right: the bits within each word first, then whole words. */
GAME_FN(0x5cd0e6, CDECLCALL, uint32_t, Mantissa_ShiftRight, (uint32_t *value, int32_t shift)) {
    int32_t words = shift / 32;
    int32_t bits = shift % 32;
    uint32_t right = (uint32_t)bits & 31;
    uint32_t left = (uint32_t)(32 - bits) & 31;
    uint32_t mask = ~(0xffffffff << right);
    uint32_t carry = 0;
    uint32_t *word = value;

    for (int32_t i = 0; i < 3; i++) {
        uint32_t old = *word;
        uint32_t low = old & mask;
        *word = (old >> right) | carry;
        carry = low << left;
        word++;
    }

    uint32_t result = 0;
    int32_t index = 2;
    for (int32_t offset = 8; offset >= 0; offset -= 4) {
        if (index < words) {
            FIELD(uint32_t, value, offset) = 0;
            result = (uint32_t)value;
        } else {
            uint32_t moved = FIELD(uint32_t, value, (uint32_t)offset - ((uint32_t)words << 2));
            FIELD(uint32_t, value, offset) = moved;
            result = moved;
        }
        index--;
    }

    return result;
}

/* a float format as the CRT describes it */
typedef struct {
    int32_t max_exponent;       /* from here up it is infinity */
    int32_t min_exponent;       /* up to here it is a denormal */
    int32_t precision;          /* bits of the mantissa */
    int32_t exponent_bits;
    int32_t width;              /* 32 or 64 */
    int32_t bias;
} FloatFormat;

/* a 12-byte extended value into the bits of a float or double. 0 zero or normal, 1 too large, 2 too small */
GAME_FN(0x5cd173, CDECLCALL, uint32_t, ExtFloat_Convert, (uint8_t *src, uint32_t *out, FloatFormat *format)) {
    uint32_t exponent_word;
    uint32_t sign;
    int32_t exponent;
    uint32_t *mantissa = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    uint32_t *saved = (uint32_t *)((uint8_t *)guest_frame() + 0x0c);
    uint32_t exponent_out;
    uint32_t result;
    uint32_t shift_by;
    uint32_t shift;
    uint32_t width;
    uint32_t packed;
    uint32_t sign_bit;
    uint32_t low_word;

    exponent_word = FIELD(uint16_t, src, 0x0a);
    sign = exponent_word & 0x8000u;
    exponent = (int32_t)(exponent_word & 0x7fffu) - 0x3fff;

    mantissa[0] = FIELD(uint32_t, src, 0x06);
    mantissa[1] = FIELD(uint32_t, src, 0x02);
    low_word = FIELD(uint16_t, src, 0x00);
    mantissa[2] = low_word << 16;

    if (exponent == -0x3fff) {
        exponent_out = 0u;
        if (CALL(Mantissa_IsZero, mantissa) != 0u) {
            result = 0u;
            goto pack;
        }
        CALL(Mantissa_Zero, mantissa);
        result = 2u;
        goto pack;
    }

    CALL(Mantissa_Copy, saved, mantissa);

    if (CALL(Mantissa_RoundAt, mantissa, format->precision) != 0u) {
        exponent = exponent + 1;
    }

    if (exponent < format->min_exponent - format->precision) {
        CALL(Mantissa_Zero, mantissa);
        exponent_out = 0u;
        result = 2u;
        goto pack;
    }

    if (exponent > format->min_exponent) {
        if (exponent < format->max_exponent) {
            shift_by = format->exponent_bits;
            exponent_out = format->bias;
            mantissa[0] &= 0x7fffffffu;
            exponent_out = exponent_out + (uint32_t)exponent;
            CALL(Mantissa_ShiftRight, mantissa, shift_by);
            result = 0u;
            goto pack;
        } else {
            CALL(Mantissa_Zero, mantissa);
            shift_by = format->exponent_bits;
            mantissa[0] |= 0x80000000u;
            CALL(Mantissa_ShiftRight, mantissa, shift_by);
            exponent_out = format->bias;
            exponent_out = exponent_out + format->max_exponent;
            result = 1u;
            goto pack;
        }
    }

    exponent_out = format->min_exponent - exponent;
    CALL(Mantissa_Copy, mantissa, saved);
    CALL(Mantissa_ShiftRight, mantissa, exponent_out);
    CALL(Mantissa_RoundAt, mantissa, format->precision);
    CALL(Mantissa_ShiftRight, mantissa, format->exponent_bits + 1u);
    exponent_out = 0u;
    result = 2u;

pack:
    shift = (31u - format->exponent_bits) & 31u;
    width = format->width;
    sign_bit = (sign != 0u) ? 0x80000000u : 0u;
    packed = (exponent_out << shift) | sign_bit | mantissa[0];

    if (width == 0x40u) {
        out[1] = packed;
        out[0] = mantissa[1];
    } else if (width == 0x20u) {
        out[0] = packed;
    }

    return result;
}

/* Converts through ExtFloat_Convert with the built-in descriptor for doubles. */
GAME_FN(0x5cd2df, CDECLCALL, uint32_t, ExtFloat_ToDouble, (uint32_t src, uint32_t out)) {
    return CALL(ExtFloat_Convert, src, out, ADDR(ExtFloat_DoubleFlag));
}

/* Converts through ExtFloat_Convert with the built-in descriptor for floats. */
GAME_FN(0x5cd2f5, CDECLCALL, uint32_t, ExtFloat_ToFloat, (uint32_t src, uint32_t out)) {
    return CALL(ExtFloat_Convert, src, out, ADDR(ExtFloat_FloatFlag));
}

/* Parses a decimal number into a temporary extended float, then converts it to a double. */
GAME_FN(0x5cd30b, CDECLCALL, uint32_t, ExtFloat_ValueToDouble, (uint32_t out, uint32_t input)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(Float_ParseDecimal, frame, (uint32_t *)(frame + 0x18), input, 0, 0, 0, 0);
    return CALL(ExtFloat_ToDouble, frame, out);
}

/* Parses a decimal number into a temporary extended float, then converts it to a float. */
GAME_FN(0x5cd338, CDECLCALL, uint32_t, ExtFloat_ValueToFloat, (uint32_t out, uint32_t input)) {
    uint32_t value[3];
    CALL(Float_ParseDecimal, value, &input, input, 0, 0, 0, 0);
    return CALL(ExtFloat_ToFloat, value, out);
}

/* formats a fixed-precision digit string, rounding from the next digit and normalizing the result */
GAME_FN(0x5cd365, CDECLCALL, uint32_t, Float_RoundDigits, (uint8_t *buf, int32_t count, uint8_t *ctx)) {
    uint8_t *digits = (uint8_t *)(uintptr_t)FIELD(uint32_t, ctx, 0x0c);
    uint8_t *dst = buf + 1;
    int32_t left = count;

    buf[0] = '0';

    if (count > 0) {
        left = 0;
        for (int32_t i = 0; i < count; i++) {
            if (*digits != 0) {
                *dst = *digits++;
            } else {
                *dst = '0';
            }
            dst++;
        }
    }

    *dst = 0;

    if (left >= 0 && (int8_t)*digits >= '5') {
        do {
            dst--;
            if (*dst != '9') {
                (*dst)++;
                break;
            }
            *dst = '0';
        } while (1);
    }

    if (buf[0] == '1') {
        FIELD(uint32_t, ctx, 0x04) += 1;
        return (uint32_t)(uintptr_t)dst;
    }
    uint32_t len = CALL(Crt_StrLen, buf + 1);
    return CALL(Mem_MoveBytes, buf, buf + 1, len + 1);
}

/* Converts the first two arguments to an 80-bit float, formats it into digits, and records
 * sign, decimal point, the format result and the text pointer for the caller. */
/* the 10-byte 80-bit float the conversion writes, on little-endian x86 */
typedef struct ExtFloat ExtFloat;

struct ExtFloat {
    uint32_t mantLo;  /* 0x00 */
    uint32_t mantHi;  /* 0x04 */
    uint16_t expSign; /* 0x08 */
};

typedef struct FormatOut FormatOut;

struct FormatOut {
    uint16_t decpt;  /* 0x00 */
    uint8_t sign;    /* 0x02 */
    uint8_t pad;     /* 0x03 */
    char text[24];   /* 0x04 */
};
_Static_assert(offsetof(FormatOut, decpt) == 0 && offsetof(FormatOut, sign) == 2 &&
               offsetof(FormatOut, text) == 4 && sizeof(FormatOut) == 28, "FormatOut");

typedef struct FormatResult FormatResult;

struct FormatResult {
    int32_t sign;    /* 0x00 */
    int32_t decpt;   /* 0x04 */
    uint32_t result; /* 0x08 */
    uint32_t text;   /* 0x0c */
};
_Static_assert(offsetof(FormatResult, sign) == 0 && offsetof(FormatResult, decpt) == 4 &&
               offsetof(FormatResult, result) == 8 && offsetof(FormatResult, text) == 0xc,
               "FormatResult");

GAME_FN(0x5cd3dc, CDECLCALL, uint32_t, Float_ToDigitsRecord,
        (uint32_t valueLo, uint32_t valueHi, uint32_t resultOut, uint32_t textOut)) {
    ExtFloat extended;
    FormatOut out;

    CALL(Float_DoubleToExtended, &extended, STACK_ARGS(uint32_t, 0));

    FormatResult *record = (FormatResult *)resultOut;
    record->result = CALL(Float_ExtendedToDigits, extended.mantLo, extended.mantHi,
                          extended.expSign, 0x11, 0, &out);
    record->sign = (int8_t)out.sign;
    record->decpt = (int16_t)out.decpt;

    CALL(Crt_StrCopy, textOut, out.text);
    record->text = textOut;

    return resultOut;
}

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
