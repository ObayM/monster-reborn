#include "../decomp.h"

/* initializes four global critical sections (pointers stored in globals) */
GAME_FN(0x5c6445, CDECLCALL, uint32_t, Crt_InitCriticalSections, (void)) {
    uint32_t init = IMPORT(InitializeCriticalSection);
    CALL_STD(init, Crt_LockSection0);
    CALL_STD(init, Crt_LockSection1);
    CALL_STD(init, Crt_LockSection2);
    return CALL_STD(init, GAME_VAR(uint32_t, 0x5f0ef4));
}
