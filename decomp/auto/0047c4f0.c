#include "../decomp.h"

/* sets up a pending request (value, extra, flag byte) if not already active, then posts an event; otherwise calls LifeDisplay_ClearHold */
GAME_FN(0x47c4f0, THISCALL, void, LifeDisplay_Change, (uint8_t *self, int32_t a, uint32_t b, uint32_t c)) {
    if (FIELD(uint8_t, self, 0x30) != 0) {
        CALL(LifeDisplay_ClearHold, self);
        return;
    }
    FIELD(uint32_t, self, 0x2c) = b;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(int32_t, self, 0x28) = a;
    FIELD(uint8_t, self, 0x30) = (uint8_t)c;
    {
        uint32_t m = (uint32_t)((a >= 0 ? 1 : 0) - 1);
        CALL(Sound_Play, (m & 0xffffffeau) + 0x1000001fu, 0);
    }
}
