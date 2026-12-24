#include "../decomp.h"

/* Blends two 16-bit RGB565 color values and stores the result in *self */
GAME_FN(0x50b3e0, THISCALL, uint32_t, Blend565_50b3e0, (uint16_t *self, uint16_t *arg)) {
    uint32_t a = *self;
    uint32_t b = *arg;
    uint32_t not_a = ~a;
    uint32_t edi = not_a & b;
    uint32_t edx = (not_a ^ b) & 0x7bde;
    uint32_t v = ((((edx + edi * 2) >> 5) & 0x421) + 0x3def) ^ 0x3def;

    *self = (uint16_t)((v | a) - (v | b));
    return (uint32_t)(uintptr_t)self;
}
