#include "../decomp.h"

/* copy a range of 8-byte elements [first,last) to dest, skipping NULL destination slots; returns advanced dest */
GAME_FN(0x45c9e0, STDCALL, uint32_t *, CopyRange8_45c9e0, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != NULL) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
        first += 2;
        dest += 2;
    } while (first != last);
    return dest;
}
