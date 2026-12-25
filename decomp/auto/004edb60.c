#include "../decomp.h"

/* nudges three color components toward a source triple via two lookup tables, then forces the alpha byte to 0xff */
GAME_FN(0x4edb60, THISCALL, uint32_t, Pixel32_MixOwnAlphaOpaqueBgr, (uint8_t *dst, uint8_t *src, int32_t param3)) {
    uint32_t off = (uint32_t)param3 + ((uint32_t)src[3] << 8);
    uint32_t t = *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + off);
    uint32_t base = 0x60ef03u + (t << 9);

    uint8_t c0 = dst[0];
    uint8_t d0 = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[0] - (uint32_t)c0);
    dst[0] = (uint8_t)(d0 + c0);

    uint8_t c1 = dst[1];
    uint8_t d1 = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[1] - (uint32_t)c1);
    dst[1] = (uint8_t)(d1 + c1);

    uint8_t c2 = dst[2];
    uint8_t d2 = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[2] - (uint32_t)c2);
    dst[3] = 0xff;
    dst[2] = (uint8_t)(d2 + c2);

    return (uint32_t)(uintptr_t)dst;
}
