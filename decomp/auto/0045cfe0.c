#include "../decomp.h"

/* sets vtable and erases the range matching self from the tree/map at 0x5f3318 */
GAME_FN(0x45cfe0, THISCALL, uint32_t, sub_45cfe0, (uint32_t *self)) {
    uint32_t local_c;
    uint32_t local_8;
    uint32_t local_4;
    uint32_t end;
    uint32_t begin;

    *self = 0x5db620;
    local_c = (uint32_t)self;
    end = CALL(Map_UpperBound_45e1c0, 0x5f3318, &local_c);
    begin = CALL(Map_LowerBound_45e170, 0x5f3318, &local_c);
    local_8 = begin;
    if (local_8 != end) {
        do {
            CALL(MapIter_Inc_45e000, &local_8);
        } while (local_8 != end);
    }
    return CALL(Tree_EraseRange_45d620, 0x5f3318, &local_4, begin, end);
}
