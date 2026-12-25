#include "../types/chain_mark.h"

/* unregisters this object's key range, then destroys and frees its chain marks */
GAME_FN(0x44ce50, THISCALL, uint32_t, ChainMarks_Destruct, (ChainMarks *self)) {
    uint32_t key;
    uint32_t upper, lower, iter, out;
    Vector *marks;
    uint8_t *end, *entry;
    uint32_t ret;

    self->unknown_00 = ADDR(ObjectList_Vtable);

    key = (uint32_t)(uintptr_t)self;
    upper = CALL(DwordMap_UpperBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    lower = CALL(DwordMap_LowerBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    iter = lower;
    while (iter != upper) {
        CALL(DwordMap_Next, &iter);
    }
    CALL(DwordMap_EraseRange, (uint32_t *)ADDR(ObjectList_Set), &out, lower, upper);

    marks = self ? &self->marks : NULL;
    end = marks->last;
    entry = marks->first;
    while (entry != end) {
        uint32_t vtbl = *(uint32_t *)entry;
        CALL_THIS(*(uint32_t *)vtbl, entry, 0);
        entry += 0x10;
    }

    ret = CALL(Mem_Free, marks->first);
    marks->first = NULL;
    marks->last = NULL;
    marks->end = NULL;
    return ret;
}
