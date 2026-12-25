#include "../decomp.h"

/* blends the low three bytes of self with src through Pixel_MulTable, each side weighted by its own alpha, and makes self opaque */
GAME_FN(0x4ee040, THISCALL, uint32_t, Pixel32_MixBothAlphasBgr, (uint8_t *self, uint8_t *src, uint32_t srcLevel, uint32_t dstLevel)) {
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t srcRow = (uint32_t)tbl[(src[3] << 8) + srcLevel] << 8;
    uint32_t dstRow = (uint32_t)tbl[(self[3] << 8) + dstLevel] << 8;

    self[0] = tbl[srcRow + src[0]] + tbl[dstRow + self[0]];
    self[1] = tbl[srcRow + src[1]] + tbl[dstRow + self[1]];
    self[2] = tbl[srcRow + src[2]] + tbl[dstRow + self[2]];
    self[3] = 0xff;
    return (uint32_t)self;
}
