#include "../types/frame_hook.h"

/* registers itself on the current thread's two hook lists */
GAME_FN(0x5491a0, THISCALL, void *, OverHook_Construct, (void *self)) {
    CALL(Hook_Construct, self);
    ((Hook *)self)->vtbl = ADDR(OverHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1c8), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_PushBack, (uint32_t *)(canvas + 0x48), (uint32_t)self);
    }

    return self;
}
