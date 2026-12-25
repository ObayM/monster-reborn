#include "../decomp.h"

/* calloc: allocate count*size zeroed bytes, via the small-block heap or HeapAlloc */
GAME_FN(0x5c50f2, CDECLCALL, void *, calloc_5c50f2, (int count, int size)) {
    uint32_t total = (uint32_t)(count * size);
    uint32_t rounded = total;
    uint32_t p;

    if (rounded < 0xffffffe1u) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 0xf) & 0xfffffff0u;
    }
    for (;;) {
        p = 0;
        if (rounded < 0xffffffe1u) {
            if (total <= GAME_VAR(uint32_t, 0x5f1c14)) {
                CALL(CrtLock_5c646e, 9);
                p = CALL(SbhAllocBlock_5ca619, total);
                CALL(LeaveCriticalSectionByIndex_5c64cf, 9);
                if (p != 0) {
                    CALL(memset_5c9b50, p, 0, total);
                    return (void *)p;
                }
            }
            p = CALL_STD(GAME_VAR(uint32_t, 0x5da164), GAME_VAR(uint32_t, 0xa596fc), 8, rounded);
            if (p != 0) return (void *)p;
        }
        if (GAME_VAR(uint32_t, 0xa53b4c) == 0) return (void *)p;
        if (CALL(sub_5cadc4, rounded) == 0) return (void *)0;
    }
}
