#include "../decomp.h"

/* Calls a cleanup method and then tail-calls another method on the same object */
GAME_FN(0x45cf00, THISCALL, uint32_t, ScreenObject_InitSortList, (void *self)) {
    CALL(ScreenObject_ConstructSortList, self);
    return CALL_THIS(AT_ScreenObject_RegisterSortListExit, self);
}
