#include "../decomp.h"

/* maps a 32-bit color through two palette tables and blends it into a 16-bit pixel */
GAME_FN(0x51df20, THISCALL, uint32_t, Tinted565_Sub,
        (const uint8_t *self, uint16_t *dst, const uint32_t *src))
{
    uint32_t color = *src;
    const uint8_t *mul = Pixel_MulTable;
    uint32_t level = (uint32_t)self[0] << 8;

    uint32_t red   = (uint32_t)mul[level + ((color >> 8) & 0xf8u)] & 0xf8u;
    uint32_t green = (uint32_t)mul[level + ((color >> 3) & 0xfcu)] & 0xfcu;
    uint32_t blue  = (uint32_t)mul[level + (((color & 0xffu) << 3) & 0xffu)] >> 3;

    uint32_t alpha = (color >> 16) & 0xfu;
    uint32_t combo = (((red << 5) | green) << 3) | blue;
    uint32_t faded = GAME_VAR(uint16_t, ADDR(Pixel_Scale565) + ((alpha << 16) | combo) * 2u);
    uint32_t src_pix = (alpha << 16) | faded;

    uint32_t dst_pix = (uint32_t)*dst;
    uint32_t t = (((~dst_pix >> 1) & 0x7befu) ^ ((src_pix >> 1) & 0x7befu)) + (~dst_pix & src_pix);
    t &= 0xffff8410u;

    uint16_t rounded = (uint16_t)(t + 0x3df0u);
    uint16_t shifted = (rounded & 0x8000u) ? (uint16_t)((rounded >> 5) | 0xf800u) : (uint16_t)(rounded >> 5);
    uint32_t sat = ((shifted & 0xfbffu) + 0x200u) ^ 0x3efu;

    uint32_t result = (sat | dst_pix) - (sat | src_pix);
    *dst = (uint16_t)result;
    return result;
}
