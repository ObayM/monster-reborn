#include "../decomp.h"

/* calls sub_4795f0 on an array of 0x10-byte elements */
GAME_FN(0x4792d0, STDCALL, void, Vector_FillStringRefs, (uint32_t elem, uint32_t count, uint32_t arg3)) {
    if (count == 0) {
        return;
    }
    do {
        CALL(SharedRef_CopyString, elem, arg3);
        elem += 0x10;
        count--;
    } while (count != 0);
}
