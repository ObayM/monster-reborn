#include "../decomp.h"

/* Zero a block of memory */
GAME_FN(0x5bddf0, CDECLCALL, void, MemZero_5bddf0, (void *dest, uint32_t size)) {
    uint32_t *dwords = (uint32_t *)dest;
    uint8_t *bytes;
    uint32_t count;

    for (count = size >> 2; count != 0; count--) {
        *dwords++ = 0;
    }
    bytes = (uint8_t *)dwords;
    for (count = size & 3; count != 0; count--) {
        *bytes++ = 0;
    }
}
