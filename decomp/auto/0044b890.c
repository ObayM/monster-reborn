#include "../decomp.h"

/* copies one byte through a pointer, skipping the write if the destination is null */
GAME_FN(0x44b890, CDECLCALL, uint32_t, CopyByteIfNonNull_44b890, (uint8_t *dst, uint8_t *src)) {
    if (dst != NULL) {
        *dst = *src;
    }
    return (uint32_t)dst;
}
