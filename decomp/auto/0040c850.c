#include "../decomp.h"

/* copy-construct range of 16-byte elements from [first,last) to dest, returns end of dest */
GAME_FN(0x40c850, STDCALL, uint32_t, UninitCopy16_40c850, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(ListNode_Link_40c8c0, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}
