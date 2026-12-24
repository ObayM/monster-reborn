#include "../decomp.h"

/* Updates the low 24 bits of a packed color using another packed color */
GAME_FN(0x505630, THISCALL, uint32_t, Color_Blend_505630, (uint8_t *self, const uint32_t *other)) {
    uint32_t c = FIELD(uint32_t, self, 0) & 0xffffff;
    uint32_t s = FIELD(uint32_t, other, 0) & 0xffffff;
    uint32_t edx = ~c;
    uint32_t edi = edx;

    edx ^= s;
    edi &= s;
    edx &= 0xfefefe;
    edx += edi * 2;
    edx >>= 8;
    edx &= 0x10101;
    edx += 0x7f7f7f;
    edx ^= 0x7f7f7f;

    edi = edx;
    edx |= c;
    edi |= s;
    edx -= edi;

    FIELD(uint16_t, self, 0) = (uint16_t)edx;
    FIELD(uint8_t, self, 2) = (uint8_t)(edx >> 16);

    return (uint32_t)self;
}
