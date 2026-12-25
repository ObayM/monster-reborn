#include "../pixels.h"

/* Fades each channel of an RGB565 pixel through the mul table, selected by the low byte of level */
GAME_FN(0x503cc0, THISCALL, uint32_t, Pixel565_FadeChannels, (uint16_t *self, uint32_t level)) {
    uint32_t base = (uint8_t)level << 8;
    uint16_t pixel = *self;

    uint32_t r = TAB8(MUL_TABLE, base + (pixel >> 8 & 0xf8)) & 0xf8;
    uint32_t g = TAB8(MUL_TABLE, base + (pixel >> 3 & 0xfc)) & 0xfc;
    uint32_t b = TAB8(MUL_TABLE, base + ((pixel & 0xff) << 3 & 0xff)) >> 3;

    *self = (uint16_t)(((r << 5) | g) << 3 | b);
    return (uint32_t)(uintptr_t)self;
}
