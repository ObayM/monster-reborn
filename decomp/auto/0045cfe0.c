#include "../decomp.h"

/* sets the vtable and erases the object's entry from the global set */
GAME_FN(0x45cfe0, THISCALL, uint32_t, ScreenObject_Destruct, (uint32_t *self)) {
    *self = ADDR(ScreenObject_Vtable);

    uint32_t key = (uint32_t)self;
    uint32_t end = CALL(ObjectSet_UpperBound, ADDR(ScreenObject_Set), &key);
    uint32_t begin = CALL(ObjectSet_LowerBound, ADDR(ScreenObject_Set), &key);

    uint32_t node = begin;
    while (node != end) CALL(ObjectSet_NextNode, &node);

    uint32_t erased;
    return CALL(ObjectSet_EraseRange, ADDR(ScreenObject_Set), &erased, begin, end);
}
