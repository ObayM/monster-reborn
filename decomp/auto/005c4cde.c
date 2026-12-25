#include "../decomp.h"

/* CRT-style wrapper: takes a lock (0x13) only if multithreading flag is set, otherwise uses an interlocked counter, then calls the inner function */
GAME_FN(0x5c4cde, CDECLCALL, uint32_t, sub_5c4cde, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t locked = 0;
    uint32_t r;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1d4), 0xa5994c);
    if (GAME_VAR(uint32_t, 0xa59948) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
        CALL(CrtLock_5c646e, 0x13);
        locked = 1;
    }
    r = CALL(sub_5c4d3b, a, b, c);
    if (locked) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, 0x13);
    } else {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1d8), 0xa5994c);
    }
    return r;
}
