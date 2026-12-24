#include "../decomp.h"

/* copies 12 bytes (3 dwords) from src to dst */
GAME_FN(0x5cd0a4, CDECLCALL, void, MemCopy3Dwords_5cd0a4, (uint32_t *dst, const uint32_t *src)) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
