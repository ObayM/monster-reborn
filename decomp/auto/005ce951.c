#include "../decomp.h"

/* Turns a string of digit values into a normalized 96-bit float: the mantissa with the exponent on top. */
GAME_FN(0x5ce951, CDECLCALL, uint32_t, Float12_PackDigits, (char *digits, uint32_t count, uint32_t *out)) {
    uint32_t term[3];
    uint32_t exponent = 0x404e;
    uint32_t result = count;

    out[0] = 0;
    out[1] = 0;
    out[2] = 0;

    for (uint32_t i = 0; i < count; i++) {
        term[0] = out[0];
        term[1] = out[1];
        term[2] = out[2];

        /* times 10: (x * 4 + x) * 2 */
        CALL(UInt96_Shl1, out);
        CALL(UInt96_Shl1, out);
        CALL(UInt96_Add, out, term);
        CALL(UInt96_Shl1, out);

        term[1] = 0;
        term[2] = 0;
        term[0] = (uint32_t)(int32_t)(signed char)digits[i];

        result = CALL(UInt96_Add, out, term);
    }

    while (out[2] == 0) {
        uint32_t middle = out[1];
        out[2] = middle >> 16;
        uint32_t low = out[0];
        exponent += 0xfff0;
        out[1] = (low >> 16) | (middle << 16);
        out[0] = low << 16;
        result = low << 16;
    }

    while ((out[2] & 0x8000) == 0) {
        result = CALL(UInt96_Shl1, out);
        exponent += 0xffff;
    }

    result = (result & 0xffff0000) | (exponent & 0xffff);
    FIELD(uint16_t, out, 0xa) = (uint16_t)exponent;
    return result;
}
