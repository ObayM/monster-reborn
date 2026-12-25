#include "../decomp.h"

/* initializes an object, removes it from per-thread lists, and initializes its vtable */
GAME_FN(0x549130, THISCALL, uint32_t, Obj_Init_549130, (uint32_t *self)) {
    uint32_t obj;

    *(uint32_t *)self = 0x5dc9b8u;

    obj = CALL(ThreadTable_FindCurrent_494470);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x1bc), (uint32_t)self);
    }

    obj = CALL(ThreadTable_FindCurrent_494620);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x3c), (uint32_t)self);
    }

    return CALL(Obj_InitVtable, self);
}
