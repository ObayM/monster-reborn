#include "../decomp.h"

/* restarts the timer from the current system time */
GAME_FN(0x565420, THISCALL, void, Timer_Reset, (void *self)) {
    if (Timer_UsesWinmm) FIELD(uint32_t, self, 4) = WIN32(timeGetTime);
    else FIELD(uint32_t, self, 4) = WIN32(GetTickCount);
    FIELD(uint32_t, self, 0xc) = 0;
}
