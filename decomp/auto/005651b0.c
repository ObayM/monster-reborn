#include "../decomp.h"

/* timer resolution init: queries timeGetDevCaps, refcounts and calls timeBeginPeriod */
GAME_FN(0x5651b0, CDECLCALL, uint32_t, Timer_Init, (void)) {
    uint32_t r = WIN32(timeGetDevCaps, 0xa53730, 8);
    if (r != 0) {
        Timer_UsesWinmm = 0;
        Timer_MinPeriod = 1;
        return 1;
    }
    uint32_t v = Timer_MinPeriod;
    uint8_t flag;
    if (v < 10) {
        flag = 1;
    } else {
        v = 1;
        flag = 0;
        Timer_MinPeriod = 1;
    }
    uint32_t cnt = GAME_VAR(uint32_t, ADDR(Timer_Count));
    Timer_UsesWinmm = flag;
    GAME_VAR(uint32_t, ADDR(Timer_Count)) = cnt + 1;
    if (cnt == 0 && flag != 0) {
        WIN32(timeBeginPeriod, v);
        v = Timer_MinPeriod;
    }
    return v;
}
