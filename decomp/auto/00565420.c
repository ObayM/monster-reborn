#include "../decomp.h"

GAME_FN(0x565420, THISCALL, void, Timer_Reset, (void *self)) {
    if (GAME_VAR(uint8_t, Timer_UsesWinmm) != 0) {
        FIELD(uint32_t, self, 4) = WIN32(timeGetTime);
        FIELD(uint32_t, self, 0xc) = 0;
        return;
    }
    FIELD(uint32_t, self, 4) = WIN32(GetTickCount);
    FIELD(uint32_t, self, 0xc) = 0;
}
