#include "../decomp.h"

/* swaps the high and low nibbles of every byte of a NUL-terminated string in place; returns the string */
GAME_FN(0x4a5ea0, CDECLCALL, uint8_t *, String_SwapNibbles, (uint8_t *s)) {
    for (uint8_t *p = s; *p != 0; p++)
        *p = (uint8_t)((*p >> 4) | (*p << 4));
    return s;
}
