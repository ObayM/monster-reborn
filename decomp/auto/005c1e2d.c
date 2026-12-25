#include "../decomp.h"

/* lazily initialises the global critical section (registering an atexit-style callback), then enters it; returns this */
GAME_FN(0x5c1e2d, THISCALL, uint32_t, CritSec_Enter, (uint32_t self)) {
    if (GAME_VAR(uint32_t, 0xa538e8) != 2) {
        if (GAME_VAR(uint32_t, 0xa538e8) == 0) {
            uint32_t r = WIN32(InterlockedExchange, 0xa538e8, 1);
            if (r == 0) {
                WIN32(InitializeCriticalSection, 0xa538d0);
                CALL(sub_5c387c, AT_DeleteLock_5c1eab);
                GAME_VAR(uint32_t, 0xa538e8) = 2;
                WIN32(EnterCriticalSection, 0xa538d0);
                return self;
            }
            if (r == 2) {
                GAME_VAR(uint32_t, 0xa538e8) = 2;
            }
        }
        while (GAME_VAR(uint32_t, 0xa538e8) == 1) {
            WIN32(Sleep, 1);
        }
        if (GAME_VAR(uint32_t, 0xa538e8) != 2) {
            return self;
        }
    }
    WIN32(EnterCriticalSection, 0xa538d0);
    return self;
}
