#include "../decomp.h"

/* finds the shortest timer period with timeGetDevCaps; if that fails or is 10 ms or more, notes 1 ms and that it isn't usable */
GAME_FN(0x565170, THISCALL, uint32_t, TimerCaps_Init, (uint32_t self)) {
    int ok = WIN32(timeGetDevCaps, ADDR(Timer_MinPeriod), 8) == 0 && Timer_MinPeriod < 10;
    if (!ok) Timer_MinPeriod = 1;
    Timer_UsesWinmm = ok;
    return self;
}
