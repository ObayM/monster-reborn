#include "../decomp.h"

/* sets this object's vtable and removes it from the current thread objects' lists */
GAME_FN(0x549330, THISCALL, uint32_t, GdiHook_Destruct, (uint32_t *self)) {
    uint32_t obj;

    *self = ADDR(GdiHook_Vtable);

    obj = CALL(ThreadTable_GetDisplay);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x1d4), (uint32_t)self);
    }

    obj = CALL(ThreadTable_GetCanvasDisplay);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x54), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}
