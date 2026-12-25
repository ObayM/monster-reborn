#include "../decomp.h"

/* lazily initialises the global critical section (registering an atexit-style callback), then enters it; returns this */
GAME_FN(0x5c1e2d, THISCALL, uint32_t, CritSec_Enter, (uint32_t self)) {
    if (GAME_VAR(uint32_t, 0xa538e8) != 2) {
        if (GAME_VAR(uint32_t, 0xa538e8) == 0) {
            uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1dc), 0xa538e8, 1);
            if (r == 0) {
                CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), 0xa538d0);
                CALL(sub_5c387c, AT_DeleteLock_5c1eab);
                GAME_VAR(uint32_t, 0xa538e8) = 2;
                CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), 0xa538d0);
                return self;
            }
            if (r == 2) {
                GAME_VAR(uint32_t, 0xa538e8) = 2;
            }
        }
        while (GAME_VAR(uint32_t, 0xa538e8) == 1) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 1);
        }
        if (GAME_VAR(uint32_t, 0xa538e8) != 2) {
            return self;
        }
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), 0xa538d0);
    return self;
}
