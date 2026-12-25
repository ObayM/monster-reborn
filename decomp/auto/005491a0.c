#include "../decomp.h"

/* Joins the display's list drawn after the GDI text. */
GAME_FN(0x5491a0, THISCALL, void *, OverHook_Construct, (void *self)) {
    CALL(Hook_Construct, self);
    FIELD(uint32_t, self, 0) = ADDR(OverHook_Vtable);
    uint32_t a = CALL(ThreadTable_GetDisplay);
    if (a != 0) {
        CALL(List_PushBack, a + 0x1c8, self);
    }
    uint32_t b = CALL(ThreadTable_GetCanvasDisplay);
    if (b != 0) {
        CALL(List_PushBack, b + 0x48, self);
    }
    return self;
}
