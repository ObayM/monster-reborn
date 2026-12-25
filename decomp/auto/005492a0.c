#include "../decomp.h"

/* constructor-like initializer: calls base init, installs vtable, registers object with current thread contexts */
GAME_FN(0x5492a0, THISCALL, uint32_t, sub_5492a0, (uint32_t *self)) {
    uint32_t obj;

    CALL(sub_549010, self);
    self[0] = 0x5dc9e0;

    obj = CALL(ThreadTable_FindCurrent_494470);
    if (obj != 0) {
        CALL(List_PushBack_5493a0, (uint32_t *)(obj + 0x1d4), (uint32_t)self);
    }

    obj = CALL(ThreadTable_FindCurrent_494620);
    if (obj != 0) {
        CALL(List_PushBack_5493a0, (uint32_t *)(obj + 0x54), (uint32_t)self);
    }

    return (uint32_t)self;
}
