#include "../decomp.h"

/* fill an array of 8-byte elements with copies of *src, skipping NULL slots */
GAME_FN(0x45ca20, STDCALL, void, Array8_FillCopy_45ca20, (uint32_t *dst, uint32_t count, uint32_t *src)) {
    for (; count != 0; count--) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}
