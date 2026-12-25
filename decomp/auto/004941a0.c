#include "../decomp.h"

/* one-time initializer that sets the guard bit, then tail-calls the initializer on the object at ThreadTable_Entries */
GAME_FN(0x4941a0, CDECLCALL, void, ThreadTable_DestructEntries, (void)) {
    uint8_t flags = ThreadTable_EntriesExitGuard;
    if ((flags & 1) == 0) {
        ThreadTable_EntriesExitGuard = (uint8_t)(flags | 1);
        CALL(Vector_FreeEntries, (void *)0x5f34c8);
    }
}
