#include "../decomp.h"

/* CRT wrapper: bumps a global counter, takes lock 0x13 if the flag is set, calls the worker, then unlocks */
GAME_FN(0x5c442d, CDECLCALL, uint32_t, sub_5c442d, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t locked = 0;
    uint32_t ret;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);
    if (GAME_VAR(uint32_t, 0xa59948) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }
    ret = CALL(wcstombs_5c448a, a, b, c);
    if (locked) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }
    return ret;
}
