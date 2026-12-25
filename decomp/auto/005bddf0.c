#include "../decomp.h"

GAME_FN(0x5bddf0, CDECLCALL, void, MemZero, (void *dest, uint32_t size)) {
    uint32_t *dwords = (uint32_t *)dest;
    for (uint32_t count = size >> 2; count != 0; count--) {
        *dwords++ = 0;
    }
    uint8_t *bytes = (uint8_t *)dwords;
    for (uint32_t count = size & 3; count != 0; count--) {
        *bytes++ = 0;
    }
}
