#include "../types/pixel.h"

/* blends a 24-bit source pixel through two byte tables, keyed on the low 24 bits */
GAME_FN(0x51e650, THISCALL, uint32_t, Tinted24_SubKeyed,
        (Tint *self, uint32_t *dst, const uint32_t *src))
{
    uint32_t pixel = *src;
    if (((self->key ^ pixel) & 0x00ffffff) == 0)
        return pixel;

    uint32_t row = self->level << 8;
    uint8_t red = Pixel_MulTable[row + (uint8_t)pixel];
    uint8_t green = Pixel_MulTable[row + (uint8_t)(pixel >> 8)];
    uint8_t blue = Pixel_MulTable[row + (uint8_t)(pixel >> 16)];

    uint32_t color = (uint32_t)Pixel_AlphaTable[red]
        | (uint32_t)Pixel_AlphaTable[green] << 8
        | (uint32_t)Pixel_AlphaTable[blue] << 16;

    uint32_t old = *dst & 0x00ffffff;
    uint32_t d = (((~old ^ color) & 0x00fefefe) + (~old & color) * 2) >> 8;
    d = ((d & 0x00010101) + 0x007f7f7f) ^ 0x007f7f7f;

    uint32_t out = (old | d) - (color | d);
    *(uint16_t *)dst = (uint16_t)out;
    *((uint8_t *)dst + 2) = (uint8_t)(out >> 16);
    return out >> 16;
}
