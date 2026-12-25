#include "../decomp.h"

/* one-shot cleanup of the sort list */
GAME_FN(0x45cf40, CDECLCALL, void, ScreenObject_DestructSortList, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f32f9);
    if (guard & 1) return;
    GAME_VAR(uint8_t, 0x5f32f9) = guard | 1;

    CALL(Mem_Free, ScreenObject_SortFirst);
    ScreenObject_SortFirst = 0;
    ScreenObject_SortLast = 0;
    ScreenObject_SortEnd = 0;
}
