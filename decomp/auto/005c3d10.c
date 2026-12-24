#include "../decomp.h"

/* the C library's memchr */
GAME_FN(0x5c3d10, CDECLCALL, const uint8_t *, memchr_5c3d10, (const uint8_t *p, uint8_t c, uint32_t size)) {
    for (; size; size--, p++)
        if (*p == c) return p;
    return 0;
}
