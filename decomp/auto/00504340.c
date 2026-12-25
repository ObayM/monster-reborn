#include "../pixels.h"

/* Fades each channel of an RGB555 pixel through the mul table, selected by the low byte of level */
GAME_FN(0x504340, THISCALL, void, Pixel555_FadeChannels, (uint16_t *self, uint32_t level)) {
    uint32_t base = (level & 0xff) << 8;
    uint16_t pixel = *self;

    uint32_t r = TAB8(MUL_TABLE, base + ((pixel & 0x7c00) >> 7)) & 0xf8;
    uint32_t g = TAB8(MUL_TABLE, base + ((pixel & 0x03e0) >> 2)) & 0xf8;
    uint32_t b = TAB8(MUL_TABLE, base + ((pixel & 0x00ff) << 3 & 0xff)) >> 3;

    *self = (uint16_t)(((r << 5) | g) << 2 | b);
}
