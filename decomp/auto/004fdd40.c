#include "../decomp.h"

/* blends a 16-bit color word in *self with *other using SNES-style math */
GAME_FN(0x4fdd40, THISCALL, uint16_t *, Pixel555_AddSat, (uint16_t *self, uint16_t *other)) {
    uint16_t a = *self;
    uint16_t b = *other;
    uint32_t t = (((uint32_t)(b ^ a) & 0x7bdeu) + ((uint32_t)(b & a) * 2u));
    t >>= 5;
    t &= 0x421u;
    t += 0x3defu;
    t ^= 0x3defu;
    *self = (uint16_t)((((uint32_t)b - t) + (uint32_t)a) | t);
    return self;
}
