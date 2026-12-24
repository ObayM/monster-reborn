#include "../decomp.h"

/* sets vtable and erases the range matching self from the tree/map at 0x5f3318 */
GAME_FN(0x45cfe0, THISCALL, uint32_t, sub_45cfe0_45cfe0, (uint32_t *self)) {
    uint32_t local_c;
    uint32_t local_8;
    uint32_t local_4;
    uint32_t end;
    uint32_t begin;

    *self = 0x5db620;
    local_c = (uint32_t)self;
    end = CALL_THIS(0x45e1c0, 0x5f3318, &local_c);
    begin = CALL_THIS(0x45e170, 0x5f3318, &local_c);
    local_8 = begin;
    if (local_8 != end) {
        do {
            CALL_THIS(0x45e000, &local_8);
        } while (local_8 != end);
    }
    return CALL_THIS(0x45d620, 0x5f3318, &local_4, begin, end);
}
