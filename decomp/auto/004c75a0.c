#include "../decomp.h"

/* if the low 24 bits of *src differ from *this, copies src's first 3 bytes to dst and zeroes dst[3] */
GAME_FN(0x4c75a0, THISCALL, uint32_t, Color_CopyIfChanged_4c75a0, (const uint8_t *self, uint8_t *dst, const uint8_t *src)) {
    if (((*(const uint32_t *)src ^ *(const uint32_t *)self) & 0xffffffu) != 0) {
        uint8_t b0 = src[0];
        uint8_t b1 = src[1];
        uint8_t b2 = src[2];
        dst[2] = b2;
        dst[1] = b1;
        dst[0] = b0;
        dst[3] = 0;
        return (uint32_t)dst;
    }
    return (uint32_t)src;
}
