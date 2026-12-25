#include "../decomp.h"

/* destructor-like: sets vtable, unregisters self from two global objects, then calls base init */
GAME_FN(0x549230, THISCALL, uint32_t, sub_549230, (uint32_t *self)) {
    uint32_t r;
    *self = 0x5dc9cc;
    r = CALL(ThreadTable_FindCurrent_494470);
    if (r != 0) {
        CALL(List_RemoveAllByValue, r + 0x1c8, self);
    }
    r = CALL(ThreadTable_FindCurrent_494620);
    if (r != 0) {
        CALL(List_RemoveAllByValue, r + 0x48, self);
    }
    return CALL(Obj_InitVtable, self);
}
