#include "../decomp.h"

/* Invokes virtual method at vtable+0x1c with reordered arguments and inverted color bytes */
GAME_FN(0x45add0, THISCALL, uint32_t, Surface_DrawLevel1C,
        (uint32_t *self, uint32_t s1, uint32_t s2, uint32_t s3,
         uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7)) {
    uint32_t a = s4 & 0xffu;
    uint32_t b = 0xffu - a;
    uint32_t colorA = a | (a << 8) | (a << 16);
    uint32_t colorB = b | (b << 8) | (b << 16);
    uint32_t fn = *(uint32_t *)(*(uint32_t *)self + 0x1c);

    return CALL_THIS(fn, self, s1, s2, s3, colorB, colorA, s5, s6, s7);
}
