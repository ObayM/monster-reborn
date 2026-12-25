#include "../decomp.h"

/* plays a sound the first frame, then advances the timer at +0x10 by 8 */
GAME_FN(0x451950, THISCALL, void, DuelStartEffect_Update, (uint8_t *self)) {
    if (FIELD(int32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x10000004, 0);
    }
    FIELD(int32_t, self, 0x10) = FIELD(int32_t, self, 0x10) + 8;
}
