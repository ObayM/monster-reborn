#include "../decomp.h"

/* sets this object's vtable and removes it from the current thread objects' lists */
GAME_FN(0x549330, THISCALL, uint32_t, Obj_Init_549330, (uint32_t *self)) {
    uint32_t obj;

    *self = 0x5dc9e0u;

    obj = CALL(ThreadTable_FindCurrent_494470);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x1d4), (uint32_t)self);
    }

    obj = CALL(ThreadTable_FindCurrent_494620);
    if (obj != 0) {
        CALL(List_RemoveAllByValue, (uint32_t *)(obj + 0x54), (uint32_t)self);
    }

    return CALL(Obj_InitVtable, self);
}
