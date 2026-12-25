#include "../decomp.h"

/* blends a 16-bit pixel at dst with src using lookup tables (alpha level from the byte at src+2) */
GAME_FN(0x4c8440, THISCALL, uint32_t, Pixel565_MixOwnAlpha, (uint16_t *dst, uint16_t *src, int32_t level)) {
    uint32_t idx = ((uint32_t)*((uint8_t *)src + 2) + ((uint32_t)level << 4)) << 4;
    uint32_t a = ((uint32_t)GAME_VAR(uint8_t, ADDR(Pixel_MulTable) + idx) & 0xf0) << 12;
    uint32_t i1 = (a ^ 0xf0000) + (uint32_t)*dst;
    uint32_t i2 = (uint32_t)*src + a;
    uint16_t r = (uint16_t)(GAME_VAR(uint16_t, 0x62ee04 + i1 * 2) + GAME_VAR(uint16_t, 0x62ee04 + i2 * 2));
    *dst = r;
    return (uint32_t)dst;
}
