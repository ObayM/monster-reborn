#include "../types/pixel.h"

/* palette-keyed pixel blend using a byte lookup table and a word lookup table */
GAME_FN(0x51e570, THISCALL, uint32_t, Tinted555_SubKeyed,
        (Tint *self, uint16_t *dst, const uint32_t *src))
{
    if (*(const uint16_t *)src == (uint16_t)self->key)
        return (uint32_t)(uintptr_t)src;

    uint32_t pixel = *src;
    uint32_t row = (self->level & 0xff) << 8;

    uint32_t red = Pixel_MulTable[row + ((pixel >> 7) & 0xf8)] & 0xf8;
    uint32_t green = Pixel_MulTable[row + ((pixel >> 2) & 0xf8)] & 0xf8;
    uint32_t blue = Pixel_MulTable[row + ((pixel << 3) & 0xff)] >> 3;

    uint32_t entry = (((red << 5) | green) << 2) | blue;
    uint32_t hi = (pixel >> 16) & 0xf;
    uint32_t color = (hi << 16) | (uint32_t)((const uint16_t *)0x82ee04)[(hi << 16) | entry];

    uint32_t old = *dst;
    uint32_t x = (((~old ^ color) & 0x7bde) + (~old & color) * 2) >> 5;
    x = ((x & 0x421) + 0x3def) ^ 0x3def;

    uint32_t out = (x | old) - (x | color);
    *dst = (uint16_t)out;
    return out;
}
