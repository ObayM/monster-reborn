#include "../decomp.h"

/* Joins the display's list drawn before the GDI text. */
GAME_FN(0x5490a0, THISCALL, uint32_t *, UnderHook_Construct, (uint32_t *self)) {
    CALL(Hook_Construct, self);
    self[0] = ADDR(UnderHook_Vtable);

    uint32_t v = CALL(ThreadTable_GetDisplay);
    if (v != 0) {
        CALL(List_PushBack, (uint32_t *)(v + 0x1bc), self);
    }

    v = CALL(ThreadTable_GetCanvasDisplay);
    if (v != 0) {
        CALL(List_PushBack, (uint32_t *)(v + 0x3c), self);
    }

    return self;
}
