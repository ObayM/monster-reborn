#include "../decomp.h"

/* Blends two packed RGB565 pixels through the two color lookup tables */
GAME_FN(0x4ed930, THISCALL, uint32_t, Pixel565_MixPerChannel, (uint16_t *dst, const uint8_t *src, uint32_t param)) {
    const uint8_t *t1 = (const uint8_t *)ADDR(Pixel_InverseTable);
    const uint8_t *t2 = (const uint8_t *)ADDR(Pixel_MulTable);
    uint16_t dest = *dst;
    uint32_t src_word = (uint32_t)src[0] | ((uint32_t)src[1] << 8);
    uint32_t s = t2[param + ((uint32_t)src[2] << 12)];
    uint32_t r = ((uint32_t)t1[s + ((dest >> 8) & 0xf8u)] +
                  (uint32_t)t2[s + ((uint32_t)src[1] & 0xf8u)]) & 0xf8u;
    uint32_t g = ((uint32_t)t1[s + ((dest >> 3) & 0xfcu)] +
                  (uint32_t)t2[s + ((src_word >> 3) & 0xfcu)]) & 0xfcu;
    uint32_t b = ((uint32_t)t2[s + (((uint32_t)src[0] << 3) & 0xffu)] +
                  (uint32_t)t1[s + (((uint32_t)(dest & 0xffu) << 3) & 0xffu)]) & 0xffu;

    *dst = (uint16_t)((r << 8) | (g << 3) | (b >> 3));
    return (uint32_t)dst;
}
