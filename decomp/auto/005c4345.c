#include "../decomp.h"

/* one character type test: the fast table normally, the resolver for wide characters */
static uint32_t ctype_flag(uint32_t ch, uint32_t mask) {
    if (Locale_MaxCharBytes > 1) {
        return CALL(Char_GetTypeMask, ch, mask);
    }
    return GAME_VAR(uint8_t *, ADDR(Ctype_Table))[ch * 2] & mask;
}

/* atoi: skip whitespace, take an optional sign, then the decimal digits */
GAME_FN(0x5c4345, CDECLCALL, int32_t, Atoi_Parse, (const uint8_t *text)) {
    while (ctype_flag(*text, 8)) {
        text++;
    }
    uint32_t c = *text++;
    uint32_t negative = (c == '-');
    if (c == '-' || c == '+') {
        c = *text++;
    }
    int32_t value = 0;
    while (ctype_flag(c, 4)) {
        value = value * 10 + c - '0';
        c = *text++;
    }
    if (negative) {
        value = -value;
    }
    return value;
}
