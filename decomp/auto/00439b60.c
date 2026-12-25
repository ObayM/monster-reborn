#include "../decomp.h"

/* blends a 16-bit pixel into dst using lookup tables, skipped when src colour equals this colour */
GAME_FN(0x439b60, THISCALL, void, Pixel_Blend16, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    uint32_t c = *src;
    if (c != *self) {
        uint32_t idx = ((FIELD(uint32_t, self, 4) << 4) + (uint32_t)(uint8_t)src[1]) << 4;
        uint32_t hi = ((uint32_t)(*(uint8_t *)(ADDR(Pixel_MulTable) + idx)) & 0xf0) << 12;
        uint16_t *tbl = (uint16_t *)0x62ee04;
        uint32_t i2 = (hi ^ 0xf0000) + (uint32_t)*dst;
        uint16_t r = (uint16_t)(tbl[i2] + tbl[c + hi]);
        *dst = r;
    }
}
