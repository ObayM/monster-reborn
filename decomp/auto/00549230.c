#include "../decomp.h"

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549230, THISCALL, uint32_t, OverHook_Destruct, (uint32_t *self)) {
    *(uint32_t *)self = ADDR(OverHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1c8), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x48), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}
