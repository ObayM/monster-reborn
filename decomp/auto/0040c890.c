#include "../decomp.h"

/* calls helper on each 16-byte element of an array */
GAME_FN(0x40c890, STDCALL, void, Array_ForEach16, (uint32_t base, uint32_t count, uint32_t arg)) {
    uint32_t i;
    if (count == 0) return;
    for (i = count; i != 0; i--) {
        CALL(ListNode_Link_40c8c0, base, arg);
        base += 0x10;
    }
}
