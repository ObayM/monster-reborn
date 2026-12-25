#include "../decomp.h"

/* converts a 565 pixel to the 555 layout in *dst */
GAME_FN(0x4c7600, THISCALL, void, Pixel555_From565, (uint16_t *dst, const uint16_t *src)) {
    uint32_t v = *src;
    uint32_t red = (v >> 8) & 0xf8;
    uint32_t green = (v >> 3) & 0xf8;
    *dst = red << 7 | green << 2 | (v & 0x1f);
}
