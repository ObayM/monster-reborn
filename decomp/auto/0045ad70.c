#include "../decomp.h"

/* Draws with a 0 to 255 level through virtual slot 0x14. */
GAME_FN(0x45ad70, THISCALL, uint32_t, Surface_DrawLevel14,
        (uint32_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t c = p4 & 0xff;
    uint32_t inv = 0xff - c;
    uint32_t cRep = (c << 16) | (c << 8) | c;
    uint32_t invRep = (inv << 16) | (inv << 8) | inv;
    uint32_t vtbl = self[0];
    uint32_t fn = *(uint32_t *)(vtbl + 0x14);

    return CALL_THIS(fn, self, p1, p2, p3, invRep, cRep, p5, p6, p7);
}
