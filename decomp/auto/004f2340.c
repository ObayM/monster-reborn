#include "../decomp.h"

/* looks up a 16-bit value via the table at 0x62ee04 and blends it into *self */
GAME_FN(0x4f2340, THISCALL, uint32_t, Pixel565_SubFaded, (uint16_t *self, uint16_t *arg)) {
    uint32_t a0 = *self;
    uint32_t b0 = *arg;
    uint32_t hi = (uint32_t)(*((uint8_t *)arg + 2) & 0xf);
    uint32_t idx = (hi << 16) + b0;
    uint32_t mapped = ((const uint16_t *)0x62ee04)[idx];

    uint32_t x = (((~a0) >> 1) & 0x7befu) ^ ((mapped >> 1) & 0x7befu);
    x = (x + ((~a0) & mapped)) & 0x8410u;
    x = (x + 0x3df0u) & 0xffffu;
    x = (x >> 5) | ((x & 0x8000u) ? 0xf800u : 0u);
    x = (((x & 0xfbffu) + 0x200u) ^ 0x3efu);

    uint32_t result = ((x | a0) - (x | mapped)) & 0xffffu;
    *self = (uint16_t)result;
    return (uint32_t)self;
}
