#include "../decomp.h"

/* CRT toupper: ASCII fast path when no locale is set, otherwise locked call to the locale-aware version */
GAME_FN(0x5c517f, CDECLCALL, int32_t, toupper_5c517f, (int32_t c)) {
    uint32_t locked = 0;
    if (GAME_VAR(int32_t, 0xa539dc) == 0) {
        if (c >= 0x61 && c <= 0x7a) {
            return c - 0x20;
        }
        return c;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);
    if (GAME_VAR(int32_t, 0xa59948) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(Toupper_5c51ee, c);
    if (locked) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }
    return c;
}
