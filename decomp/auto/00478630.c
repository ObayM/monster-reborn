#include "../decomp.h"

/* copies 16-byte elements from [first,last) to dest by calling a per-element copy; returns the end of dest */
GAME_FN(0x478630, STDCALL, uint32_t, Vector_CopyTileRefs, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyTile, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}
