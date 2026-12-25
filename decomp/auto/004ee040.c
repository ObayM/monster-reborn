#include "../decomp.h"

/* mixes the low three bytes of self with src through the lookup table at Pixel_MulTable and sets self[3] to 0xff */
GAME_FN(0x4ee040, THISCALL, uint32_t, Pixel32_MixBothAlphasBgr, (uint8_t *self, uint8_t *src, uint32_t a, uint32_t b)) {
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t hi_src = (uint32_t)tbl[((uint32_t)src[3] << 8) + a] << 8;
    uint32_t hi_self = (uint32_t)tbl[((uint32_t)self[3] << 8) + b] << 8;
    uint8_t x, y;

    x = src[0];
    y = self[0];
    self[0] = (uint8_t)(tbl[hi_src + x] + tbl[hi_self + y]);

    y = self[1];
    x = src[1];
    self[1] = (uint8_t)(tbl[hi_src + x] + tbl[hi_self + y]);

    x = src[2];
    y = self[2];
    self[2] = (uint8_t)(tbl[hi_src + x] + tbl[hi_self + y]);

    self[3] = 0xff;
    return (uint32_t)self;
}
