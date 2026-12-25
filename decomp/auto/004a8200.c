#include "../decomp.h"

/* copies 16-byte blocks from [src, end) to dst, returns the end of the destination range */
GAME_FN(0x4a8200, CDECLCALL, uint32_t *, Vector_CopyRects, (uint32_t *src, uint32_t *end, uint32_t *dst)) {
    if (src == end) {
        return dst;
    }
    do {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (src != end);
    return dst;
}
