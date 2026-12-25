#include "../decomp.h"

/* resets a timer object: records current tick count (timeGetTime or GetTickCount) and clears state fields */
GAME_FN(0x545730, THISCALL, void, Timer_Reset_545730, (uint32_t *self)) {
    uint32_t t;
    if (GAME_VAR(uint8_t, Timer_UsesWinmm) != 0) {
        t = CALL_STD(GAME_VAR(uint32_t, 0x5da330));
    } else {
        t = CALL_STD(GAME_VAR(uint32_t, 0x5da1e8));
    }
    FIELD(uint32_t, self, 0x8) = t;
    FIELD(uint8_t, self, 0x120) = 0;
    FIELD(uint32_t, self, 0x124) = 0;
    FIELD(uint32_t, self, 0x128) = 0;
}
