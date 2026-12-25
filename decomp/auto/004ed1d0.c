#include "../decomp.h"

/* mixes *in through two 16-bit lookup tables into *out unless *in's first word equals self's */
GAME_FN(0x4ed1d0, THISCALL, void, Keyed555_MixOwnAlpha, (uint8_t *self, uint16_t *out, const uint8_t *in))
{
    const uint8_t *alpha_table = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint16_t *mix_table = (const uint16_t *)ADDR(Pixel_Scale555);

    uint16_t color = *(const uint16_t *)in;
    if (color == *(const uint16_t *)self)
        return;

    uint32_t alpha = FIELD(uint32_t, self, 4);
    uint32_t blue = in[2];
    uint32_t index = ((alpha << 4) + blue) << 4;
    uint32_t weight = (uint32_t)(alpha_table[index] & 0xf0u) << 12;

    uint16_t dst = *out;
    uint32_t faded = (weight ^ 0xf0000u) + (uint32_t)dst;
    uint32_t full = weight + (uint32_t)color;
    *out = (uint16_t)(mix_table[faded] + mix_table[full]);
}
