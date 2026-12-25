#include "../decomp.h"

/* blends three color bytes using a delta table chosen by src[3] and a selector */
GAME_FN(0x4ed790, THISCALL, uint8_t *, Pixel24_MixOwnAlphaBgr, (uint8_t *dst, const uint8_t *src, uint32_t sel)) {
    uint32_t idx = *(uint8_t *)(ADDR(Pixel_MulTable) + (((uint32_t)src[3] << 8) + sel));
    uint32_t base = idx << 9;

    uint8_t d0 = dst[0];
    uint8_t s0 = src[0];
    uint8_t r0 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s0 - (uint32_t)d0));
    uint8_t v0 = (uint8_t)(d0 + r0);
    uint8_t d1 = dst[1];
    dst[0] = v0;

    uint8_t s1 = src[1];
    uint8_t r1 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s1 - (uint32_t)d1));
    uint8_t v1 = (uint8_t)(d1 + r1);
    uint8_t d2 = dst[2];
    dst[1] = v1;

    uint8_t s2 = src[2];
    uint8_t r2 = *(uint8_t *)(ADDR(Pixel_DiffTable) + base + ((uint32_t)s2 - (uint32_t)d2));
    dst[2] = (uint8_t)(d2 + r2);

    return dst;
}
