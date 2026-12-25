#include "../decomp.h"

/* CRT tolower with the locale lock: ASCII fast path when no locale is set, otherwise the locked locale-aware path */
GAME_FN(0x5c4193, CDECLCALL, int32_t, CRT_ToLower_5c4193, (int32_t c)) {
    uint32_t locked = 0;
    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        if (c >= 0x41 && c <= 0x5a) {
            return c + 0x20;
        }
        return c;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);
    if (GAME_VAR(uint32_t, 0xa59948) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }
    c = (int32_t)CALL(CRT_ToLower_5c4202, c);
    if (locked) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }
    return c;
}
