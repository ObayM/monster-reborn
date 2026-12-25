#include "../decomp.h"

/* nudges three color components toward a source triple via two lookup tables, then forces the alpha byte to 0xff */
GAME_FN(0x4edb60, THISCALL, uint32_t, Pixel32_MixOwnAlphaOpaqueBgr, (uint8_t *dst, uint8_t *src, int32_t level)) {
    uint32_t base = ADDR(Pixel_DiffTable) + ((uint32_t)Pixel_MulTable[(uint32_t)level + ((uint32_t)src[3] << 8)] << 9);

    uint8_t old = dst[0];
    uint8_t mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[0] - (uint32_t)old);
    dst[0] = mixed + old;

    old = dst[1];
    mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[1] - (uint32_t)old);
    dst[1] = mixed + old;

    old = dst[2];
    mixed = *(const uint8_t *)(uintptr_t)(base + (uint32_t)src[2] - (uint32_t)old);
    dst[3] = 0xff;
    dst[2] = mixed + old;

    return (uint32_t)(uintptr_t)dst;
}
