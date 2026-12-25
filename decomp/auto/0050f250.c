#include "../decomp.h"

GAME_FN(0x50f250, THISCALL, void, PixelPair555_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t esi = *self;
    uint32_t ecx = *other;
    uint32_t edx = ~esi;
    uint32_t edi = edx;

    edx &= ecx;
    edi ^= ecx;
    edi &= 0x7bde7bde;
    edx = edi + edx * 2;
    edx >>= 5;
    edx &= 0x04210421;
    edx += 0x3def3def;
    edx ^= 0x3def3def;

    edi = edx;
    edx |= esi;
    edi |= ecx;
    edx -= edi;

    *self = edx;
}
