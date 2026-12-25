#include "../decomp.h"

/* cycles a small state/counter field (at +0x04) down through 1..4, with two override conditions */
GAME_FN(0x467a90, THISCALL, void, DeckTable_PrevArea, (uint8_t *self)) {
    int32_t old = FIELD(int32_t, self, 0x4);
    int32_t nv = old - 1;
    FIELD(int32_t, self, 0x4) = nv;
    if (old == 0) {
        FIELD(int32_t, self, 0x4) = 4;
    }
    if (FIELD(int32_t, self, 0x8ec) == 1 && FIELD(int32_t, self, 0x4) == 0) {
        FIELD(int32_t, self, 0x4) = 1;
    }
    if (TrunkPanel_SlideX == 0 && FIELD(int32_t, self, 0x4) == 4) {
        FIELD(int32_t, self, 0x4) = 3;
    }
}
