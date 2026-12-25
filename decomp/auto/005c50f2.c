#include "../decomp.h"

/* calloc: allocate count*size zeroed bytes, via the small-block heap or HeapAlloc */
GAME_FN(0x5c50f2, CDECLCALL, void *, Crt_Calloc, (int count, int size)) {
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
            if (total <= Sbh_Threshold) {
                CALL(Crt_Lock, 9);
                p = CALL(Sbh_AllocBlock, total);
                CALL(Crt_Unlock, 9);
                if (p != 0) {
                    CALL(Crt_MemSet, p, 0, total);
                    return (void *)p;
                }
            }
            p = WIN32(HeapAlloc, Heap_Handle, 8, rounded);
            if (p != 0) return (void *)p;
        }
        if (Heap_NewMode == 0) return (void *)p;
        if (CALL(Heap_CallNewHandler, rounded) == 0) return (void *)0;
    }
}
