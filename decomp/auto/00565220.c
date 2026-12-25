#include "../decomp.h"

/* decrement timer period refcount; call timeEndPeriod when it reaches zero and a period was set */
GAME_FN(0x565220, CDECLCALL, void, Timer_EndPeriod, (void)) {
    GAME_VAR(int32_t, Timer_Count) = GAME_VAR(int32_t, Timer_Count) - 1;
    if (GAME_VAR(int32_t, Timer_Count) == 0 && GAME_VAR(uint8_t, Timer_UsesWinmm) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da314), GAME_VAR(uint32_t, 0xa53730));
    }
}
