#include "../decomp.h"

/* the C library's strncmp */
GAME_FN(0x5c5e20, CDECLCALL, int, Crt_StrNCompare, (const uint8_t *a, const uint8_t *b, uint32_t size)) {
    for (; size; size--, a++, b++) {
        if (*a != *b) return *a < *b ? -1 : 1;
        if (!*a) break;
    }
    return 0;
}
