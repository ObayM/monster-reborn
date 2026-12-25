#include "../decomp.h"

/* initializes an object, removes it from per-thread lists, and initializes its vtable */
GAME_FN(0x549130, THISCALL, uint32_t, UnderHook_Destruct, (uint32_t *self)) {
    uint32_t obj;

    *(uint32_t *)self = ADDR(UnderHook_Vtable);

    obj = CALL(ThreadTable_GetDisplay);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x1bc), (uint32_t)self);
    }

    obj = CALL(ThreadTable_GetCanvasDisplay);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x3c), (uint32_t)self);
    }

    return CALL(Hook_Destruct, self);
}
