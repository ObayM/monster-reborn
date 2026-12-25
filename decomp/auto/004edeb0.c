#include "../decomp.h"

/* blends two RGB555 pixels using per-pixel palette/table offsets */
static uint8_t BlendTableRead_4edeb0(uint32_t index)
{
    uint32_t addr = ADDR(Pixel_MulTable) + index;
    return GAME_VAR(uint8_t, addr);
}

GAME_FN(0x4edeb0, FASTCALL, uint16_t *, Pixel555_MixBothAlphas,
        (uint16_t *dst, uint32_t unused_edx, uint16_t *src,
         uint32_t srcTableOff, uint32_t dstTableOff))
{
    uint16_t dstWord = *dst;
    uint16_t srcWord = *src;
    uint8_t dstExtra = ((const uint8_t *)dst)[2];
    uint8_t srcExtra = ((const uint8_t *)src)[2];

    uint8_t srcBase = BlendTableRead_4edeb0(srcTableOff + ((uint32_t)srcExtra << 12));
    uint8_t dstBase = BlendTableRead_4edeb0(dstTableOff + ((uint32_t)dstExtra << 12));

    uint8_t red = (uint8_t)(BlendTableRead_4edeb0((uint32_t)dstBase + (((uint32_t)dstWord >> 7) & 0xf8)) +
                            BlendTableRead_4edeb0((uint32_t)srcBase + (((uint32_t)srcWord >> 7) & 0xf8)));
    red = (uint8_t)(red & 0xf8);

    uint8_t green = (uint8_t)(BlendTableRead_4edeb0((uint32_t)dstBase + (((uint32_t)dstWord >> 2) & 0xf8)) +
                              BlendTableRead_4edeb0((uint32_t)srcBase + (((uint32_t)srcWord >> 2) & 0xf8)));
    green = (uint8_t)(green & 0xf8);

    uint8_t blue = (uint8_t)(BlendTableRead_4edeb0((uint32_t)dstBase + (uint8_t)(dstWord << 3)) +
                             BlendTableRead_4edeb0((uint32_t)srcBase + (uint8_t)(srcWord << 3)));
    blue = (uint8_t)(blue >> 3);

    *dst = (uint16_t)((((((uint32_t)red << 5) | (uint32_t)green) << 2) | (uint32_t)blue));
    return dst;
}
