#include "../decomp.h"

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549330, THISCALL, uint32_t, GdiHook_Destruct, (uint32_t *self)) {
    *(uint32_t *)self = ADDR(GdiHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1d4), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x54), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}
