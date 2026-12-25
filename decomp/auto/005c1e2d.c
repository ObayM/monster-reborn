#include "../decomp.h"

/* enters the global critical section, creating it on first use and waiting while another thread builds it */
GAME_FN(0x5c1e2d, THISCALL, uint32_t, CritSec_Enter, (uint32_t self)) {
    if (Lockit_State == 2) {
        WIN32(EnterCriticalSection, 0xa538d0);
        return self;
    }
    if (Lockit_State == 0) {
        uint32_t previous = WIN32(InterlockedExchange, 0xa538e8, 1);
        if (previous == 0) {
            WIN32(InitializeCriticalSection, 0xa538d0);
            CALL(Exit_Register, AT_CritSec_DeleteAtExit);
            Lockit_State = 2;
            WIN32(EnterCriticalSection, 0xa538d0);
            return self;
        }
        if (previous == 2) {
            Lockit_State = 2;
        }
    }
    while (Lockit_State == 1) {
        WIN32(Sleep, 1);
    }
    if (Lockit_State != 2) {
        return self;
    }
    WIN32(EnterCriticalSection, 0xa538d0);
    return self;
}
