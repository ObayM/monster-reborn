#include "../decomp.h"

/* copies the 8-byte elements of [first, last) to dest, stepping over NULL destination slots,
 * and returns dest past the last element copied */
GAME_FN(0x45c9e0, STDCALL, uint32_t *, Vector8_CopyRange, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    while (first != last) {
        if (dest != NULL) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
        first += 2;
        dest += 2;
    }
    return dest;
}
