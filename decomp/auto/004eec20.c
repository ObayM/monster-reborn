#include "../decomp.h"

/* folds a 32-bit word from another object into *self using a mixed bitwise formula */
GAME_FN(0x4eec20, THISCALL, uint32_t, PixelPair565_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;
    uint32_t inv = ~a;
    uint32_t v = (inv & b) + (((inv ^ b) >> 1) & 0x7bef7befu);
    v &= 0x84108410u;
    v += 0x3df7bdf0u;
    v = (uint32_t)(((int32_t)v) >> 5);
    v &= 0xfbff7bffu;
    v += 0x02004200u;
    v ^= 0x03ef7befu;
    *self = (v | a) - (v | b);
    return (uint32_t)(uintptr_t)self;
}
