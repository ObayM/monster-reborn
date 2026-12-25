#include "../decomp.h"

/* advances a cursor by 4 in [this+0x10] until it reaches 0x200, then clears the byte flag at [this+0x14] */
GAME_FN(0x451e40, THISCALL, uint32_t, DuelEndEffect_Update, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0x10);
    if (v == 0x200) {
        FIELD(uint8_t, self, 0x14) = 0;
        return 0x200;
    }
    v += 4;
    FIELD(uint32_t, self, 0x10) = v;
    return v;
}
