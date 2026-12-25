#include "../decomp.h"

/* classifies a position: 3 if x is past the limit, -1 if x is too small, else 0/1/2 by y thresholds */
GAME_FN(0x46a880, THISCALL, int32_t, DeckTable_RowAt, (uint32_t self, int32_t x, int32_t y)) {
    int32_t limit = (int32_t)(((FIELD(int32_t, self, 0x8ec) != 1) ? 0xFFFFFFFFu : 0u) & GAME_VAR(uint32_t, ADDR(TrunkPanel_SlideX))) + 0x2a8;
    if (x > limit) {
        return 3;
    }
    if (x < 0xd9) {
        return -1;
    }
    if (y < 0x187) {
        return 0;
    }
    return (y > 0x1f3) + 1;
}
