#include "../decomp.h"

/* decrement timer period refcount; call timeEndPeriod when it reaches zero and a period was set */
GAME_FN(0x565220, CDECLCALL, void, Timer_EndPeriod_565220, (void)) {
    GAME_VAR(int32_t, 0xa5373c) = GAME_VAR(int32_t, 0xa5373c) - 1;
    if (GAME_VAR(int32_t, 0xa5373c) == 0 && GAME_VAR(uint8_t, 0xa53738) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da314), GAME_VAR(uint32_t, 0xa53730));
    }
}
