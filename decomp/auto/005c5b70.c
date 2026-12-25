#include "../decomp.h"

/* CRT malloc: small-block heap allocation with fallback to HeapAlloc */
GAME_FN(0x5c5b70, CDECLCALL, uint32_t, Malloc_5c5b70, (uint32_t size)) {
    if (size <= GAME_VAR(uint32_t, 0x5f1c14)) {
        CALL(CrtLock_5c646e, 9);
        uint32_t p = CALL(SbhAllocBlock_5ca619, size, 9);
        CALL(LeaveCriticalSectionByIndex_5c64cf, 9, size, 9);
        if (p != 0) {
            return p;
        }
    }
    if (size == 0) {
        size = 1;
    }
    size = (size + 0xf) & 0xfffffff0u;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da164), GAME_VAR(uint32_t, 0xa596fc), 0, size);
}
