#include "../types/pixel.h"

/* tints the 565 source pixel through the mul table and an indexed fade palette, then averages it into dest */
GAME_FN(0x51dba0, THISCALL, uint32_t, Tinted555_Add,
        (Tint *self, uint16_t *dest, uint32_t *src)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint16_t *palette = (const uint16_t *)ADDR(Pixel_Scale555);

    uint32_t value = *src;
    uint32_t base = (uint32_t)(uint8_t)self->level << 8;

    uint32_t red = mulTable[base + ((value >> 7) & 0xf8)] & 0xf8;
    uint32_t green = mulTable[base + ((value >> 2) & 0xf8)] & 0xf8;
    uint32_t blue = mulTable[base + ((value << 3) & 0xff)] >> 3;

    uint32_t packed = ((((red << 5) | green) << 2) | blue) & 0xffff;
    uint32_t pal = palette[(((value >> 16) & 0xf) << 16) + packed];
    uint32_t pixel = *dest;

    uint32_t mask = ((pal ^ pixel) & 0x7bde) + (pal & pixel) * 2;
    mask = (mask >> 5) & 0x421;
    mask = (mask + 0x3def) ^ 0x3def;

    uint32_t out = (pal - mask + pixel) | mask;
    *dest = (uint16_t)out;
    return out;
}
