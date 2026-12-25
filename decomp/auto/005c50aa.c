#include "../decomp.h"

/* CRT free(): releases a block through the small-block heap if it owns it, else HeapFree */
GAME_FN(0x5c50aa, CDECLCALL, void, CrtFree_5c50aa, (void *p)) {
    if (p != NULL) {
        uint32_t r;
        CALL(CrtLock_5c646e, 9);
        r = CALL(Table_FindRegion, (uint32_t)p);
        if (r != 0) {
            CALL(Pool_FreeBlock, r, (uint32_t)p);
            CALL(LeaveCriticalSectionByIndex_5c64cf, 9);
            return;
        }
        CALL(LeaveCriticalSectionByIndex_5c64cf, 9);
        CALL_STD(GAME_VAR(uint32_t, 0x5da168), GAME_VAR(uint32_t, 0xa596fc), 0, (uint32_t)p);
    }
}
