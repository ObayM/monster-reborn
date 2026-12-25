#include "../decomp.h"

/* table-indexed transform that combines two 16-bit table entries into *pOut */
GAME_FN(0x4ed670, THISCALL, void, Pixel555_MixPattern,
        (uint32_t *self, uint16_t *pOut, uint16_t *pIn, uint32_t a3, uint32_t a4))
{
    uint32_t base = *self;
    uint32_t idx = ((a4 & 0xf) << 4) + (a3 & 0xf);
    uint32_t b0 = ((uint8_t *)(uintptr_t)base)[idx];
    uint32_t b1 = *((uint8_t *)pIn + 2);
    uint32_t t = (b0 << 4) + b1;
    uint8_t tableByte = ((uint8_t *)&GAME_VAR(uint8_t, ADDR(Pixel_MulTable)))[t << 4];
    uint32_t sel = ((uint32_t)(tableByte & 0xf0)) << 12;

    uint32_t oldOut = *pOut;
    uint32_t oldIn = *pIn;
    uint32_t idx1 = (sel ^ 0xf0000) + oldOut;
    uint16_t v1 = (&GAME_VAR(uint16_t, ADDR(Pixel_Scale555)))[idx1];
    uint32_t idx2 = sel + oldIn;
    uint16_t v2 = (&GAME_VAR(uint16_t, ADDR(Pixel_Scale555)))[idx2];

    *pOut = (uint16_t)(v1 + v2);
}
