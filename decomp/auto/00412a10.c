#include "../decomp.h"

/* counts elements in a range by stepping an iterator, then calls 0x412cd0 on the range */
GAME_FN(0x412a10, THISCALL, uint32_t, sub_412a10, (uint32_t self, uint32_t arg)) {
    uint32_t it;
    uint32_t end = CALL_THIS(0x413840, self, arg);
    uint32_t begin = CALL_THIS(0x4137f0, self, arg);
    uint32_t count = 0;
    it = begin;
    while (it != end) {
        count++;
        CALL_THIS(0x412a60, (uint32_t)&it);
    }
    CALL_THIS(0x412cd0, self, (uint32_t)&it, begin, end);
    return count;
}
