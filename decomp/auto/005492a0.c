#include "../decomp.h"

/* Joins the display's list that draws with a device context. */
GAME_FN(0x5492a0, THISCALL, uint32_t, GdiHook_Construct, (uint32_t *self)) {
    uint32_t obj;

    CALL(Hook_Construct, self);
    self[0] = ADDR(GdiHook_Vtable);

    obj = CALL(ThreadTable_GetDisplay);
    if (obj != 0) {
        CALL(List_PushBack, (uint32_t *)(obj + 0x1d4), (uint32_t)self);
    }

    obj = CALL(ThreadTable_GetCanvasDisplay);
    if (obj != 0) {
        CALL(List_PushBack, (uint32_t *)(obj + 0x54), (uint32_t)self);
    }

    return (uint32_t)self;
}
