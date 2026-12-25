#include "../decomp.h"

/* folds a 32-bit word from another object into *self using a mixed bitwise formula */
GAME_FN(0x4eec20, THISCALL, uint32_t, PixelPair565_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t current = *self;
    uint32_t faded = *other;
    uint32_t inv = ~current;
    uint32_t v = (inv & faded) + (((inv ^ faded) >> 1) & 0x7bef7bef);
    v &= 0x84108410;
    v += 0x3df7bdf0;
    v = (uint32_t)((int32_t)v >> 5);
    v &= 0xfbff7bff;
    v += 0x02004200;
    v ^= 0x03ef7bef;
    *self = (v | current) - (v | faded);
    return (uint32_t)(uintptr_t)self;
}
