#include "../decomp.h"

/* CRT _lock(n): lazily allocate and enter the critical section for lock number n */
GAME_FN(0x5c646e, CDECLCALL, uint32_t, CrtLock_5c646e, (int32_t n)) {
    uint32_t *slot = (uint32_t *)(0x5f0ef0 + n * 4);
    if (*slot == 0) {
        uint32_t cs = CALL(malloc_5c5b32, 0x18);
        if (cs == 0) {
            CALL(amsg_exit, 0x11);
        }
        CALL(CrtLock_5c646e, 0x11);
        if (*slot == 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), cs);
            *slot = cs;
        } else {
            CALL(CrtFree_5c50aa, cs);
        }
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x11);
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), *slot);
}
