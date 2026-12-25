#include "../decomp.h"

/* CRT heap init: creates the process heap and initializes it, destroying it on failure */
GAME_FN(0x5ca249, CDECLCALL, uint32_t, Crt_HeapInit, (int32_t flags)) {
    uint32_t heap = WIN32(HeapCreate, (uint32_t)(flags == 0), 0x1000, 0);
    Heap_Handle = heap;
    if (heap == 0) {
        return 0;
    }
    if (CALL(Sbh_Init) != 0) {
        return 1;
    }
    WIN32(HeapDestroy, Heap_Handle);
    return 0;
}
