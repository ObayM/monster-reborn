#include "../decomp.h"

/* sets flag byte at +4, packs three small fields into a 16-bit value, then calls two methods on this */
GAME_FN(0x43c550, THISCALL, uint32_t, Pile_SetPlace, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    uint16_t v;
    self[4] = 1;
    v = (uint16_t)(((((c & 1) << 14) | (b & 0x1f)) << 1) | (a & 1));
    CALL(CardView_MoveTo, self, &v);
    return CALL(CardView_SnapToSpot, self);
}
