#include "../decomp.h"

/* CRT _lock(n): lazily allocate and enter the critical section for lock number n */
GAME_FN(0x5c646e, CDECLCALL, uint32_t, Crt_Lock, (int32_t n)) {
    uint32_t *slot = (uint32_t *)(ADDR(Crt_Locks) + n * 4);
    if (*slot == 0) {
        uint32_t cs = CALL(Crt_Malloc, 0x18);
        if (cs == 0) {
            CALL(Crt_FatalExit, 0x11);
        }
        CALL(Crt_Lock, 0x11);
        if (*slot == 0) {
            WIN32(InitializeCriticalSection, cs);
            *slot = cs;
        } else {
            CALL(Crt_Free, cs);
        }
        CALL(Crt_Unlock, 0x11);
    }
    return WIN32(EnterCriticalSection, *slot);
}
