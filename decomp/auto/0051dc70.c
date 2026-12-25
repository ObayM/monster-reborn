#include "../types/pixel.h"

/* remaps a 24-bit color through two tables selected by the tint level, then blends it into the destination */
GAME_FN(0x51dc70, THISCALL, uint32_t, Tinted24_Add, (Tint *self, uint32_t *dst, uint32_t *src)) {
    const uint8_t *mulTable = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alphaTable = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t color = *src;
    uint32_t base = self->level << 8;

    uint32_t blue = color & 0xff;
    uint32_t green = (color >> 8) & 0xff;
    uint32_t red = (color >> 16) & 0xff;

    uint32_t outRed = alphaTable[mulTable[base + red]];
    uint32_t outGreen = alphaTable[mulTable[base + green]];
    uint32_t outBlue = alphaTable[mulTable[base + blue]];

    uint32_t remapped = outBlue | (outGreen << 8) | (outRed << 16);
    uint32_t old = (*dst) & 0xffffff;

    uint32_t avg = ((remapped ^ old) & 0xfefefe) + ((remapped & old) << 1);
    avg >>= 8;
    avg &= 0x010101;
    avg += 0x7f7f7f;
    avg ^= 0x7f7f7f;

    uint32_t out = ((remapped - avg) + old) | avg;

    *(uint16_t *)(void *)dst = (uint16_t)out;
    *((uint8_t *)dst + 2) = (uint8_t)(out >> 16);

    return out >> 16;
}
