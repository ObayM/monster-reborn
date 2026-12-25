#include "../decomp.h"

/* one-shot cleanup of the sort list */
GAME_FN(0x45cf40, CDECLCALL, void, ScreenObject_DestructSortList, (void)) {
    uint8_t guard = ScreenObject_SortListGuard;
    if (guard & 1) return;
    ScreenObject_SortListGuard = guard | 1;

    CALL(Mem_Free, ScreenObject_SortFirst);
    ScreenObject_SortFirst = 0;
    ScreenObject_SortLast = 0;
    ScreenObject_SortEnd = 0;
}
