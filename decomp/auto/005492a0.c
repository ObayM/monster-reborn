#include "../decomp.h"

/* Joins the display's list that draws with a device context. */
GAME_FN(0x5492a0, THISCALL, uint32_t, GdiHook_Construct, (uint32_t *self)) {
    CALL(Hook_Construct, self);
    *(uint32_t *)self = ADDR(GdiHook_Vtable);

    uint32_t display = CALL(ThreadTable_GetDisplay);
    if (display != 0) {
        CALL(List_PushBack, (uint32_t *)(display + 0x1d4), (uint32_t)self);
    }

    uint32_t canvas = CALL(ThreadTable_GetCanvasDisplay);
    if (canvas != 0) {
        CALL(List_PushBack, (uint32_t *)(canvas + 0x54), (uint32_t)self);
    }

    return (uint32_t)self;
}
