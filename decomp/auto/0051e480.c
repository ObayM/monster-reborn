#include "../types/pixel.h"

/* converts a 32-bit source pixel into a 16-bit destination pixel using per-object and global lookup tables */
GAME_FN(0x51e480, THISCALL, uint32_t, Tinted565_SubKeyed,
        (const Tint *self, uint16_t *dst, const uint32_t *src))
{
    if (*(const uint16_t *)src == (uint16_t)self->key)
        return (uint32_t)(uintptr_t)src;

    uint32_t pixel = *src;
    uint32_t level = (uint32_t)*(const uint8_t *)self << 8;
    const uint16_t *shades = (const uint16_t *)ADDR(Pixel_Scale565);

    uint32_t red = Pixel_MulTable[level + ((pixel >> 8) & 0xf8)] & 0xf8;
    uint32_t green = Pixel_MulTable[level + ((pixel >> 3) & 0xfc)] & 0xfc;
    uint32_t blue = Pixel_MulTable[level + (((pixel & 0xff) << 3) & 0xff)] >> 3;

    uint32_t entry = (((red << 5) | green) << 3) | blue;
    uint32_t bank = ((pixel >> 16) & 0xf) << 16;
    uint32_t color = bank | shades[bank + entry];

    uint32_t old = *dst;

    uint32_t blend = (~old) >> 1;
    blend &= 0x7bef;
    uint32_t half = color >> 1;
    half &= 0x7bef;
    blend ^= half;
    blend += (~old) & color;
    blend &= 0xffff8410;

    uint16_t packed = (uint16_t)((blend + 0x3df0) & 0xffff);
    uint16_t carry = packed >> 5;
    if (packed & 0x8000)
        carry |= 0xf800;
    uint32_t tint = (uint32_t)(carry & 0xfbff);
    tint = (tint + 0x200) ^ 0x3ef;

    uint32_t out = (tint | old) - (tint | color);
    *dst = (uint16_t)out;
    return out;
}
