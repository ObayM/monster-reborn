#include "../pixels.h"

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
