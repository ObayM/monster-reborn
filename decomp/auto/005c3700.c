#include "../decomp.h"

/* the C library's strncpy */
GAME_FN(0x5c3700, CDECLCALL, char *, strncpy_5c3700, (char *to, const char *from, uint32_t size)) {
    uint32_t i = 0;
    for (; i < size && from[i]; i++) to[i] = from[i];
    for (; i < size; i++) to[i] = 0;
    return to;
}
