#include "../decomp.h"

/* releases and closes the mutex handle stored at +4, then clears it */
GAME_FN(0x54d550, THISCALL, void, Mutex_Release_54d550, (void *self)) {
    if (FIELD(uint32_t, self, 4) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da090), FIELD(uint32_t, self, 4));
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 4) = 0;
    }
}
