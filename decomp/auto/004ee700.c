#include "../decomp.h"

/* blend two RGB565-style packed pixel pairs (average) into *self */
GAME_FN(0x4ee700, THISCALL, void, PixelPair565_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t b = *other;
    uint32_t a = *self;
    uint32_t t = ((((b ^ a) >> 1) & 0x7bef7befu) + (b & a)) & 0x84108410u;
    t = (uint32_t)(((int32_t)(t + 0x3df7bdf0u)) >> 5);
    t &= 0xfbff7bffu;
    t = (t + 0x2004200u) ^ 0x3ef7befu;
    *self = ((b - t) + a) | t;
}
