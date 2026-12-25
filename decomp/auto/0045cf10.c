#include "../decomp.h"

/* Resets state at ScreenObject_SortList..ScreenObject_SortEnd, storing the high byte of this */
GAME_FN(0x45cf10, THISCALL, void, ScreenObject_ConstructSortList, (void *self)) {
    ScreenObject_SortList = (uint8_t)((uintptr_t)self >> 24);
    ScreenObject_SortFirst = 0;
    ScreenObject_SortLast = 0;
    ScreenObject_SortEnd = 0;
}
