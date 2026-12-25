#include "../decomp.h"

/* advances a counter at self+4 modulo 5, resetting it to 0 on certain conditions */
GAME_FN(0x467a50, THISCALL, void, DeckTable_NextArea, (uint32_t self)) {
    int32_t v = (int32_t)FIELD(uint32_t, self, 0x4) + 1;
    int32_t rem = v % 5;
    FIELD(int32_t, self, 0x4) = rem;
    if ((FIELD(uint32_t, self, 0x8ec) == 1 && rem == 2) ||
        (GAME_VAR(uint32_t, ADDR(TrunkPanel_SlideX)) == 0 && rem == 4)) {
        FIELD(uint32_t, self, 0x4) = 0;
    }
}
