#include "../decomp.h"

/* transforms a 24-bit RGB value through lookup tables and blends it into an output pixel */
GAME_FN(0x51e0d0, THISCALL, uint32_t, Tinted24_Sub,
        (const uint32_t *self, uint8_t *out, const uint32_t *in))
{
    uint32_t color = *in;
    uint32_t level = self[0] << 8;
    const uint8_t *mul = Pixel_MulTable;
    const uint8_t *alpha = Pixel_AlphaTable;

    uint32_t faded = (uint32_t)alpha[mul[level + (color & 0xffu)]]
                   | ((uint32_t)alpha[mul[level + ((color >> 8) & 0xffu)]] << 8)
                   | ((uint32_t)alpha[mul[level + ((color >> 16) & 0xffu)]] << 16);

    uint32_t dst_color = *(const uint32_t *)out & 0xffffffu;
    uint32_t inv = ~dst_color;
    uint32_t sat = ((((inv ^ faded) & 0xfefefeu) + ((inv & faded) << 1)) >> 8) & 0x010101u;
    sat = (sat + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t result = (dst_color | sat) - (faded | sat);

    *(uint16_t *)out = (uint16_t)result;
    out[2] = (uint8_t)(result >> 16);
    return result >> 16;
}
