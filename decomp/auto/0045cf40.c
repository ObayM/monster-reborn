#include "../decomp.h"

/* one-time cleanup: calls Mem_Free with the global at ScreenObject_SortFirst, then clears three globals */
GAME_FN(0x45cf40, CDECLCALL, void, ScreenObject_DestructSortList, (void)) {
    if ((GAME_VAR(uint8_t, 0x5f32f9) & 1) == 0) {
        uint32_t value = ScreenObject_SortFirst;
        GAME_VAR(uint8_t, 0x5f32f9) |= 1;
        CALL(Mem_Free, value);
        ScreenObject_SortFirst = 0;
        ScreenObject_SortLast = 0;
        ScreenObject_SortEnd = 0;
    }
}
