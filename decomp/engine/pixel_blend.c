/* 16-bit pixel blend */
#include "../decomp.h"

/* blends a 16-bit pixel into dst using lookup tables, skipped when src colour equals this colour */
GAME_FN(0x439b60, THISCALL, void, Pixel_Blend16, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    uint32_t color = *src;
    if (color == *self)
        return;

    uint32_t entry = ((FIELD(uint32_t, self, 4) << 4) + (uint32_t)(uint8_t)src[1]) << 4;
    uint32_t row = (uint32_t)(Pixel_MulTable[entry] & 0xf0) << 12;
    uint16_t *tbl = (uint16_t *)ADDR(Pixel_Scale565);
    *dst = (uint16_t)(tbl[(row ^ 0xf0000) + *dst] + tbl[color + row]);
}
