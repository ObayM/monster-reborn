#include "../decomp.h"

/* CRT free(): releases a block through the small-block heap if it owns it, else HeapFree */
GAME_FN(0x5c50aa, CDECLCALL, void, Crt_Free, (void *p)) {
    if (p != NULL) {
        uint32_t region;
        CALL(Crt_Lock, 9);
        region = CALL(Sbh_FindRegion, (uint32_t)p);
        if (region != 0) {
            CALL(Sbh_FreeBlock, region, (uint32_t)p);
            CALL(Crt_Unlock, 9);
            return;
        }
        CALL(Crt_Unlock, 9);
        WIN32(HeapFree, Heap_Handle, 0, (uint32_t)p);
    }
}
