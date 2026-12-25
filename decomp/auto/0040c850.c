#include "../decomp.h"

/* copy-construct range of 16-byte elements from [first,last) to dest, returns end of dest */
GAME_FN(0x40c850, STDCALL, uint32_t, Vector_CopyEffectRefs, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyEffect, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}
