#include "../decomp.h"

/* unpacks a 16-bit colour value into a packed 16-bit output value */
GAME_FN(0x4c7740, THISCALL, uint32_t, ConvertColor_4c7740, (uint16_t *self, uint16_t *src)) {
    uint32_t v = *src;
    uint32_t a = (v >> 7) & 0xf8;
    uint32_t b = (v >> 2) & 0xf8;

    a = (a << 5) | b;
    a = (a << 3) | (v & 0x1f);
    *self = (uint16_t)a;

    return (uint32_t)self;
}
