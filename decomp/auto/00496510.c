#include "../decomp.h"

/* copies a 2-dword value (e.g. a point) from src to dst if dst is non-null */
GAME_FN(0x496510, CDECLCALL, void, CopyTwoDwords_496510, (uint32_t *dst, uint32_t *src)) {
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
}
