#include "../decomp.h"

/* CRT _msize: returns usable size of a heap block (small-block heap or HeapSize) */
GAME_FN(0x5c725c, CDECLCALL, uint32_t, Crt_Msize, (void *ptr)) {
    uint32_t size;
    CALL(Crt_Lock, 9);
    if (CALL(Sbh_FindRegion, ptr) != 0) {
        size = FIELD(uint32_t, ptr, -4) - 9;
        CALL(Crt_Unlock, 9);
    } else {
        CALL(Crt_Unlock, 9);
        size = WIN32(HeapSize, Heap_Handle, 0, ptr);
    }
    return size;
}
