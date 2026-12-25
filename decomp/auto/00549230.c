#include "../decomp.h"

/* destructor-like: sets vtable, unregisters self from two global objects, then calls base init */
GAME_FN(0x549230, THISCALL, uint32_t, OverHook_Destruct, (uint32_t *self)) {
    uint32_t r;
    *self = ADDR(OverHook_Vtable);
    r = CALL(ThreadTable_GetDisplay);
    if (r != 0) {
        CALL(List_RemoveAllByValue, r + 0x1c8, self);
    }
    r = CALL(ThreadTable_GetCanvasDisplay);
    if (r != 0) {
        CALL(List_RemoveAllByValue, r + 0x48, self);
    }
    return CALL(Hook_Destruct, self);
}
