#include "../decomp.h"

/* Combines two RGB555 pixels through the game's color lookup tables. */
GAME_FN(0x4eda00, THISCALL, uint16_t *, Pixel555_MixPerChannel,
        (uint16_t *self, uint16_t *other, uint32_t offset))
{
    uint16_t a = *self;
    uint16_t b = *other;
    uint32_t initialIndex =
        offset + ((uint32_t)((const uint8_t *)other)[2] << 12);
    uint32_t u = *(const uint8_t *)(ADDR(Pixel_MulTable) + initialIndex);

    uint32_t aRed   = ((uint32_t)a >> 7) & 0xf8u;
    uint32_t bRed   = ((uint32_t)b >> 7) & 0xf8u;
    uint32_t aGreen = ((uint32_t)a >> 2) & 0xf8u;
    uint32_t bGreen = ((uint32_t)b >> 2) & 0xf8u;
    uint32_t aBlue  = (uint32_t)(uint8_t)((uint8_t)a << 3);
    uint32_t bBlue  = (uint32_t)(uint8_t)((uint8_t)b << 3);

    uint32_t red =
        ((uint32_t)(uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_InverseTable) + u + aRed) +
            *(const uint8_t *)(ADDR(Pixel_MulTable) + u + bRed))) & 0xf8u;

    uint32_t green =
        ((uint32_t)(uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_InverseTable) + u + aGreen) +
            *(const uint8_t *)(ADDR(Pixel_MulTable) + u + bGreen))) & 0xf8u;

    uint32_t blue =
        ((uint32_t)(uint8_t)(
            *(const uint8_t *)(ADDR(Pixel_MulTable) + u + bBlue) +
            *(const uint8_t *)(ADDR(Pixel_InverseTable) + u + aBlue))) >> 3;

    *self = (uint16_t)(((((red << 5) | green) << 2) | blue));
    return self;
}
