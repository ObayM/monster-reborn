#include "../decomp.h"

/* calls SharedRef_CopyString on each 0x10-byte element of an array */
GAME_FN(0x4792d0, STDCALL, void, Vector_FillStringRefs, (uint32_t base, uint32_t count, uint32_t list)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyString, base, list);
        base += 0x10;
    }
}
