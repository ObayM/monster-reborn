#include "../decomp.h"

/* expands a 565 pixel into four bytes in red, green, blue, zero order, returning dst */
GAME_FN(0x4c7700, THISCALL, uint8_t *, Pixel32_From565, (uint8_t *dst, const uint16_t *src)) {
    uint16_t v = *src;
    dst[1] = (v >> 3) & 0xfc;
    dst[0] = (v >> 8) & 0xf8;
    dst[2] = v << 3;
    dst[3] = 0;
    return dst;
}
