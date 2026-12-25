#include "../decomp.h"

/* counts elements in a range by stepping an iterator, then calls DwordMap_EraseRange on the range */
GAME_FN(0x412a10, THISCALL, uint32_t, DwordMap_EraseKey, (uint32_t self, uint32_t arg)) {
    uint32_t it;
    uint32_t end = CALL(DwordMap_UpperBound, self, arg);
    uint32_t begin = CALL(DwordMap_LowerBound, self, arg);
    uint32_t count = 0;
    it = begin;
    while (it != end) {
        count++;
        CALL(DwordMap_Next, (uint32_t)&it);
    }
    CALL(DwordMap_EraseRange, self, (uint32_t)&it, begin, end);
    return count;
}
