#include "../decomp.h"

/* Moves the cursor 8 steps on and sets the flag while it is short of a shifted bound */
GAME_FN(0x457500, THISCALL, void, CoinEffect_Update, (uint8_t *self)) {
    int32_t cursor = FIELD(int32_t, self, 0x10) + 8;
    int32_t bound = (FIELD(int32_t, self, 0x14) + 4) << 7;
    FIELD(int32_t, self, 0x10) = cursor;
    FIELD(uint8_t, self, 0x4) = cursor < bound;
}
