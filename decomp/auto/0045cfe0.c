#include "../decomp.h"

/* sets vtable and erases the range matching self from the tree/map at ScreenObject_Set */
GAME_FN(0x45cfe0, THISCALL, uint32_t, ScreenObject_Destruct, (uint32_t *self)) {
    uint32_t local_c;
    uint32_t local_8;
    uint32_t local_4;
    uint32_t end;
    uint32_t begin;

    *self = ADDR(ScreenObject_Vtable);
    local_c = (uint32_t)self;
    end = CALL(ObjectSet_UpperBound, 0x5f3318, &local_c);
    begin = CALL(ObjectSet_LowerBound, 0x5f3318, &local_c);
    local_8 = begin;
    if (local_8 != end) {
        do {
            CALL(ObjectSet_NextNode, &local_8);
        } while (local_8 != end);
    }
    return CALL(ObjectSet_EraseRange, 0x5f3318, &local_4, begin, end);
}
