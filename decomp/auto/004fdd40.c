#include "../decomp.h"

/* blends two 16-bit color words using SNES-style math and stores the result in this */
GAME_FN(0x4fdd40, THISCALL, uint16_t *, Pixel555_AddSat, (uint16_t *self, uint16_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;
    uint32_t t = (((b ^ a) & 0x7bde) + (b & a) * 2) >> 5 & 0x421;
    t = (t + 0x3def) ^ 0x3def;
    *self = (uint16_t)((b - t + a) | t);
    return self;
}
