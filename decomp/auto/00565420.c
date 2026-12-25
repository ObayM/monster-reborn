#include "../decomp.h"

GAME_FN(0x565420, THISCALL, void, Timer_Reset, (void *self)) {
    if (GAME_VAR(uint8_t, Timer_UsesWinmm) != 0) {
        FIELD(uint32_t, self, 4) = CALL_STD(GAME_VAR(uint32_t, 0x5da330));
        FIELD(uint32_t, self, 0xc) = 0;
        return;
    }
    FIELD(uint32_t, self, 4) = CALL_STD(GAME_VAR(uint32_t, 0x5da1e8));
    FIELD(uint32_t, self, 0xc) = 0;
}
