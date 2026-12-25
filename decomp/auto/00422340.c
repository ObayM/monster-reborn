#include "../decomp.h"

/* calls List_InsertNode_422370 for each of count 0x10-byte elements and returns the last call's value */
GAME_FN(0x422340, STDCALL, uint32_t, Array_ForEach, (uint32_t base, uint32_t count, uint32_t arg)) {
    uint32_t ret = 0;
    while (count != 0) {
        ret = CALL(List_InsertNode_422370, base, arg);
        base += 0x10;
        --count;
    }
    return ret;
}
