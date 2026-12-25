#include "../decomp.h"

/* calls SharedRef_CopyArray on each 0x10-byte element of an array */
GAME_FN(0x479230, STDCALL, void, Vector_FillArrayRefs, (uint32_t base, uint32_t count, uint32_t owner)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyArray, base, owner);
        base += 0x10;
    }
}
