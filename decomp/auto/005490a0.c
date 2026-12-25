#include "../types/frame_hook.h"

/* Joins the display's list drawn before the GDI text. */
GAME_FN(0x5490a0, THISCALL, uint32_t *, UnderHook_Construct, (Hook *self)) {
    CALL(Hook_Construct, self);
    self->vtbl = ADDR(UnderHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1bc), self);
    }

    display = CALL(ThreadTable_GetCanvasDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x3c), self);
    }

    return (uint32_t *)self;
}
