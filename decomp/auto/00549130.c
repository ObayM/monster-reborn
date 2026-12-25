#include "../types/frame_hook.h"

/* removes itself from the current thread's two hook lists, then runs the base destructor */
GAME_FN(0x549130, THISCALL, uint32_t, UnderHook_Destruct, (Hook *self)) {
    ((Hook *)self)->vtbl = ADDR(UnderHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(display + 0x1bc), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(canvas + 0x3c), (uint32_t)self);
    }

    return CALL(Hook_Destruct, (uint32_t *)self);
}
