#include "../decomp.h"

/* transforms a packed 32-bit source color through a byte table and blends it into *self */
GAME_FN(0x50e0d0, THISCALL, uint32_t, Pixel32_SubFaded, (uint32_t *self, const uint32_t *src)) {
    uint32_t packed = *src;
    uint8_t b0 = (uint8_t)packed;
    uint8_t b1 = (uint8_t)(packed >> 8);
    uint8_t b2 = (uint8_t)(packed >> 16);
    uint8_t b3 = (uint8_t)(packed >> 24);

    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t row = (uint32_t)b3 << 8;

    uint32_t t2 = tbl[row + b2];
    uint32_t t1 = tbl[row + b1];
    uint32_t t0 = tbl[row + b0];
    uint32_t key = t0 | (t1 << 8) | (t2 << 16);

    uint32_t old = *self;
    uint32_t notold = ~old;

    uint32_t x = (notold ^ key) & 0xfefefeu;
    uint32_t y = notold & key;
    x = x + y * 2u;
    x >>= 8;
    x &= 0x10101u;
    x += 0x7f7f7fu;
    x ^= 0x7f7f7fu;

    uint32_t lhs = x | old;
    uint32_t rhs = x | key;
    *self = lhs - rhs;

    return (uint32_t)(uint32_t)self;
}
