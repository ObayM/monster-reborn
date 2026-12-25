#include "../decomp.h"

/* atoi: skip whitespace, optional sign, parse decimal digits using the CRT ctype table */
GAME_FN(0x5c4345, CDECLCALL, int32_t, Atoi_Parse, (const uint8_t *s)) {
    uint32_t c, sign, r;
    int32_t n;
    for (;;) {
        if (Locale_MaxCharBytes > 1) {
            r = CALL(Char_GetTypeMask, (uint32_t)*s, 8);
        } else {
            r = (uint32_t)(GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(uint32_t)*s * 2] & 8);
        }
        if (r == 0) break;
        s++;
    }
    c = *s++;
    sign = c;
    if (c == 0x2d || c == 0x2b) {
        c = *s++;
    }
    n = 0;
    for (;;) {
        if (Locale_MaxCharBytes > 1) {
            r = CALL(Char_GetTypeMask, c, 4);
        } else {
            r = (uint32_t)(GAME_VAR(uint8_t *, ADDR(Ctype_Table))[c * 2] & 4);
        }
        if (r == 0) break;
        n = (int32_t)(c + (uint32_t)n * 10u - 0x30u);
        c = *s++;
    }
    if (sign == 0x2d) n = (int32_t)(0u - (uint32_t)n);
    return n;
}
