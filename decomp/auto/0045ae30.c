#include "../decomp.h"

/* forwards to vtable slot +0x24 with an expanded/inverted color value */
GAME_FN(0x45ae30, THISCALL, uint32_t, Surface_DrawLevel24, (uint32_t *self, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    uint32_t v = p5 & 0xffu;
    uint32_t inv = 0xffu - v;
    uint32_t vrgb = (v << 16) | (v << 8) | v;
    uint32_t invrgb = (inv << 16) | (inv << 8) | inv;

    return CALL_THIS(((uint32_t *)*self)[9], self, p2, p3, p4, invrgb, vrgb, p6, p7, p8);
}
