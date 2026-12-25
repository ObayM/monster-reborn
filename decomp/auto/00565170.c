#include "../decomp.h"

/* finds the shortest timer period with timeGetDevCaps; if that fails or is 10 ms or more, notes 1 ms and that it isn't usable */
GAME_FN(0x565170, THISCALL, uint32_t, TimerCaps_Init, (uint32_t self)) {
    int ok = CALL_STD(GAME_VAR(uint32_t, 0x5da31c), 0xa53730, 8) == 0 && GAME_VAR(uint32_t, 0xa53730) < 10;
    if (!ok) GAME_VAR(uint32_t, 0xa53730) = 1;
    GAME_VAR(uint8_t, Timer_UsesWinmm) = ok;
    return self;
}
