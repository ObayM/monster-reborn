#include "../decomp.h"

/* copy-construct/assign 16-byte elements from [first,last) to dest; returns the dest end */
GAME_FN(0x478130, STDCALL, uint32_t, Vector_CopyArrayRefs, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyArray, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}
