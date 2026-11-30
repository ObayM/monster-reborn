#include "../decomp.h"

/* swaps the high and low nibbles of every byte of a NUL-terminated string in place; returns the string */
GAME_FN(0x4a5ea0, CDECLCALL, uint8_t *, Str_SwapNibbles_4a5ea0, (uint8_t *s)) {
    uint8_t *p = s;
    uint8_t c = *p;
    while (c != 0) {
        *p = (uint8_t)((c >> 4) | (uint8_t)(c << 4));
        c = p[1];
        p++;
    }
    return s;
}
