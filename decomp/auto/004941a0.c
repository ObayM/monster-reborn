#include "../decomp.h"

/* on the way out, free the thread table once */
GAME_FN(0x4941a0, CDECLCALL, void, ThreadTable_DestructEntries, (void)) {
    if (!(ThreadTable_EntriesExitGuard & 1)) {
        ThreadTable_EntriesExitGuard |= 1;
        CALL(Vector_FreeEntries, &ThreadTable_Entries);
    }
}
