#include "../decomp.h"

/* CRT malloc: small-block heap allocation with fallback to HeapAlloc */
GAME_FN(0x5c5b70, CDECLCALL, uint32_t, Heap_Allocate, (uint32_t size)) {
    if (size <= Sbh_Threshold) {
        CALL(Crt_Lock, 9);
        uint32_t p = CALL(Sbh_AllocBlock, size, 9);
        CALL(Crt_Unlock, 9, size, 9);
        if (p != 0) {
            return p;
        }
    }
    if (size == 0) {
        size = 1;
    }
    size = (size + 0xf) & 0xfffffff0u;
    return WIN32(HeapAlloc, Heap_Handle, 0, size);
}
