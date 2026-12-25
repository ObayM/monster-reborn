#include "../decomp.h"

/* increments a counter at offset 0x10 and records whether it is still below 0x18 */
GAME_FN(0x4531a0, THISCALL, void, DisableEffect_Update, (uint8_t *self)) {
    int32_t v = FIELD(int32_t, self, 0x10) + 1;
    FIELD(int32_t, self, 0x10) = v;
    FIELD(uint8_t, self, 0x04) = (uint8_t)(v < 0x18);
}
