#include "../decomp.h"

/* the C library's memset */
GAME_FN(0x5c9b50, CDECLCALL, uint8_t *, memset_5c9b50, (uint8_t *to, uint8_t c, uint32_t size)) {
    for (uint32_t i = 0; i < size; i++) to[i] = c;
    return to;
}
