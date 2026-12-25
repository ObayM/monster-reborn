#include "../decomp.h"

/* reads one byte of the multiply table that sits at Pixel_MulTable */
static uint8_t MulByte(uint32_t index)
{
    uint32_t addr = ADDR(Pixel_MulTable) + index;
    return GAME_VAR(uint8_t, addr);
}

/* Blends two 555 pixels, each weighted by its own alpha byte. */
GAME_FN(0x4edeb0, FASTCALL, uint16_t *, Pixel555_MixBothAlphas,
        (uint16_t *dst, uint32_t unused_edx, uint16_t *src,
         uint32_t srcLevel, uint32_t dstLevel))
{
    uint16_t dstPixel = *dst;
    uint16_t srcPixel = *src;
    uint8_t dstAlpha = ((const uint8_t *)dst)[2];
    uint8_t srcAlpha = ((const uint8_t *)src)[2];

    uint8_t srcBase = MulByte(srcLevel + ((uint32_t)srcAlpha << 12));
    uint8_t dstBase = MulByte(dstLevel + ((uint32_t)dstAlpha << 12));

    uint8_t red = (uint8_t)(MulByte((uint32_t)dstBase + (((uint32_t)dstPixel >> 7) & 0xf8)) +
                            MulByte((uint32_t)srcBase + (((uint32_t)srcPixel >> 7) & 0xf8)));
    red = (uint8_t)(red & 0xf8);

    uint8_t green = (uint8_t)(MulByte((uint32_t)dstBase + (((uint32_t)dstPixel >> 2) & 0xf8)) +
                              MulByte((uint32_t)srcBase + (((uint32_t)srcPixel >> 2) & 0xf8)));
    green = (uint8_t)(green & 0xf8);

    uint8_t blue = (uint8_t)(MulByte((uint32_t)dstBase + (uint8_t)(dstPixel << 3)) +
                             MulByte((uint32_t)srcBase + (uint8_t)(srcPixel << 3)));
    blue = (uint8_t)(blue >> 3);

    *dst = (uint16_t)(((((uint32_t)red << 5) | (uint32_t)green) << 2) | (uint32_t)blue);
    return dst;
}
