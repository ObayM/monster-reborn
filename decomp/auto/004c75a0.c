#include "../decomp.h"

/* if the low 24 bits of *src differ from the key in *this, copies src's first 3 bytes to dst and makes dst transparent */
GAME_FN(0x4c75a0, THISCALL, uint32_t, Keyed32_Copy, (const uint8_t *self, uint8_t *dst, const uint8_t *src)) {
    uint32_t src_word = *(const uint32_t *)src;
    if ((src_word ^ *(const uint32_t *)self) & 0xffffff) {
        dst[2] = (uint8_t)(src_word >> 16);
        dst[1] = (uint8_t)(src_word >> 8);
        dst[0] = (uint8_t)src_word;
        dst[3] = 0;
        return (uint32_t)dst;
    }
    return (uint32_t)src;
}
