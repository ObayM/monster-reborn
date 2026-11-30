#include "../decomp.h"

/* elapsed time of a timer: stored delta if running count > 0, else current tick minus start */
GAME_FN(0x5653e0, THISCALL, int32_t, Timer_GetElapsed_5653e0, (uint8_t *self)) {
    if (FIELD(int32_t, self, 0xc) > 0) {
        return FIELD(int32_t, self, 8) - FIELD(int32_t, self, 4);
    }
    if (GAME_VAR(uint8_t, 0xa53738) != 0) {
        uint32_t t = CALL_STD(GAME_VAR(uint32_t, 0x5da330));
        return (int32_t)(t - FIELD(uint32_t, self, 4));
    }
    {
        uint32_t t = CALL_STD(GAME_VAR(uint32_t, 0x5da1e8));
        return (int32_t)(t - FIELD(uint32_t, self, 4));
    }
}
