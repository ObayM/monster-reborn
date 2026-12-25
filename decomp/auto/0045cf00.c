#include "../decomp.h"

/* builds the sort list, then registers its one-shot cleanup */
GAME_FN(0x45cf00, THISCALL, uint32_t, ScreenObject_InitSortList, (void *self)) {
    CALL(ScreenObject_ConstructSortList, self);
    return CALL_THIS(AT_ScreenObject_RegisterSortListExit, self);
}
