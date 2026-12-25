#include "../decomp.h"

/* copies 12 bytes (3 dwords) from src to dst */
GAME_FN(0x5cd0a4, CDECLCALL, void, Mantissa_Copy, (uint32_t *dst, const uint32_t *src)) {
    for (int32_t i = 0; i < 3; ++i) {
        dst[i] = src[i];
    }
}
