#include "../decomp.h"

/* returns [g+0x50] when one of four slots is non-empty and its id differs from this+0xb4, else -1 */
GAME_FN(0x46e4c0, THISCALL, uint32_t, DeckEdit_GetIdleFilm, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *obj = FIELD(uint8_t *, self, 0xc);
    uint32_t *vt = FIELD(uint32_t *, obj, 0x248);
    CALL_THIS(vt[1], obj + 0x248, frame + 0x10, frame + 0x0c);
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile));
    uint8_t *p = self + 0x5390;
    int i;
    for (i = 0; i < 4; i++, p += 0x10) {
        uint32_t a = FIELD(uint32_t, p, 0);
        if (a == 0) continue;
        if (((FIELD(uint32_t, p, 4) - a) & 0xfffffff0u) == 0) continue;
        if (g == 0) continue;
        if (FIELD(uint32_t, self, 0xb4) != FIELD(uint32_t, g, 0x50))
            return FIELD(uint32_t, g, 0x50);
    }
    return 0xffffffff;
}
