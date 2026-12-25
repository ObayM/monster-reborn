#include "../decomp.h"

/* copies 16-byte elements from [first,last) to dest by calling a per-element copy; returns the end of dest */
GAME_FN(0x478630, STDCALL, uint32_t, Vector_CopyTileRefs, (uint8_t *first, uint8_t *last, uint8_t *dest)) {
    while (first != last) {
        CALL(SharedRef_CopyTile, dest, first);
        first += 0x10;
        dest += 0x10;
    }
    return (uint32_t)dest;
}
