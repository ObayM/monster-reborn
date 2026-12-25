#include "../decomp.h"

/* bumps a counter at +0x10 by 8; if it was zero, calls an init/error routine first */
GAME_FN(0x451950, THISCALL, void, DuelStartEffect_Update, (uint32_t *self)) {
    if (FIELD(int32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x10000004, 0);
    }
    FIELD(int32_t, self, 0x10) = FIELD(int32_t, self, 0x10) + 8;
}
