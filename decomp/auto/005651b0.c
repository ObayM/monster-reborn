#include "../decomp.h"

/* timer resolution init: queries timeGetDevCaps, refcounts and calls timeBeginPeriod */
GAME_FN(0x5651b0, CDECLCALL, uint32_t, Timer_Init, (void)) {
    if (WIN32(timeGetDevCaps, ADDR(Timer_MinPeriod), 8) != 0) {
        Timer_UsesWinmm = 0;
        Timer_MinPeriod = 1;
        return 1;
    }
    uint32_t period = Timer_MinPeriod;
    int usable = period < 10;
    if (!usable) {
        period = 1;
        Timer_MinPeriod = 1;
    }
    uint32_t count = GAME_VAR(uint32_t, ADDR(Timer_Count));
    Timer_UsesWinmm = usable;
    GAME_VAR(uint32_t, ADDR(Timer_Count)) = count + 1;
    if (count == 0 && usable) {
        WIN32(timeBeginPeriod, period);
        period = Timer_MinPeriod;
    }
    return period;
}
