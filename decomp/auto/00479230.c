#include "../decomp.h"

/* calls helper on each element of an array of 16-byte entries */
GAME_FN(0x479230, STDCALL, void, Vector_FillArrayRefs, (uint32_t base, uint32_t count, uint32_t arg)) {
    while (count != 0) {
        CALL(SharedRef_CopyArray, base, arg);
        base += 0x10;
        count--;
    }
}
