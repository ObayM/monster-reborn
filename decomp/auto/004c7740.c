#include "../decomp.h"

/* shifts a 15-bit RGB555 pixel into a 5-6-5 pixel */
GAME_FN(0x4c7740, THISCALL, uint32_t, Pixel565_From555, (uint16_t *self, uint16_t *src)) {
    uint32_t color = *src;
    uint32_t moved = (color >> 7) & 0xf8;
    uint32_t spread = (color >> 2) & 0xf8;

    moved = (moved << 5) | spread;
    color = (moved << 3) | (color & 0x1f);
    *self = (uint16_t)color;

    return (uint32_t)self;
}
