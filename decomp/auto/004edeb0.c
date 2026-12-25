#include "../decomp.h"

/* reads one byte of the multiply table that sits at Pixel_MulTable */
static uint8_t MulByte(uint32_t index)
{
    return Pixel_MulTable[index];
}

/* Blends two 555 pixels, each weighted by its own alpha byte. */
GAME_FN(0x4edeb0, FASTCALL, uint16_t *, Pixel555_MixBothAlphas,
        (uint16_t *dst, uint32_t unused_edx, uint16_t *src,
         uint32_t srcLevel, uint32_t dstLevel))
{
    uint16_t dstColor = *dst;
    uint16_t srcColor = *src;
    uint8_t dstAlpha = ((const uint8_t *)dst)[2];
    uint8_t srcAlpha = ((const uint8_t *)src)[2];

    uint8_t srcBase = MulByte(srcLevel + (srcAlpha << 12));
    uint8_t dstBase = MulByte(dstLevel + (dstAlpha << 12));

    uint8_t red = MulByte(dstBase + ((dstColor >> 7) & 0xf8)) +
                  MulByte(srcBase + ((srcColor >> 7) & 0xf8));
    red &= 0xf8;

    uint8_t green = MulByte(dstBase + ((dstColor >> 2) & 0xf8)) +
                    MulByte(srcBase + ((srcColor >> 2) & 0xf8));
    green &= 0xf8;

    uint8_t blue = MulByte(dstBase + (uint8_t)(dstColor << 3)) +
                   MulByte(srcBase + (uint8_t)(srcColor << 3));
    blue >>= 3;

    *dst = ((red << 5) | green) << 2 | blue;
    return dst;
}
