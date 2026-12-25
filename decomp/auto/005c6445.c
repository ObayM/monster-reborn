#include "../decomp.h"

/* initializes four global critical sections (pointers stored in globals) */
GAME_FN(0x5c6445, CDECLCALL, uint32_t, InitCriticalSections_5c6445, (void)) {
    uint32_t fn = IMPORT(InitializeCriticalSection);
    CALL_STD(fn, GAME_VAR(uint32_t, 0x5f0f34));
    CALL_STD(fn, GAME_VAR(uint32_t, 0x5f0f24));
    CALL_STD(fn, GAME_VAR(uint32_t, 0x5f0f14));
    return CALL_STD(fn, GAME_VAR(uint32_t, 0x5f0ef4));
}
