#include "../decomp.h"

/* timer resolution init: queries timeGetDevCaps, refcounts and calls timeBeginPeriod */
GAME_FN(0x5651b0, CDECLCALL, uint32_t, Timer_Init, (void)) {
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da31c), 0xa53730, 8);
    if (r != 0) {
        GAME_VAR(uint8_t, Timer_UsesWinmm) = 0;
        GAME_VAR(uint32_t, 0xa53730) = 1;
        return 1;
    }
    uint32_t v = GAME_VAR(uint32_t, 0xa53730);
    uint8_t flag;
    if (v < 10) {
        flag = 1;
    } else {
        v = 1;
        flag = 0;
        GAME_VAR(uint32_t, 0xa53730) = 1;
    }
    uint32_t cnt = GAME_VAR(uint32_t, Timer_Count);
    GAME_VAR(uint8_t, Timer_UsesWinmm) = flag;
    GAME_VAR(uint32_t, Timer_Count) = cnt + 1;
    if (cnt == 0 && flag != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da318), v);
        v = GAME_VAR(uint32_t, 0xa53730);
    }
    return v;
}
