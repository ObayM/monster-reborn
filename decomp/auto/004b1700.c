#include "../decomp.h"

/* copies a 3-byte value from the stack argument into this */
GAME_FN(0x4b1700, THISCALL, uint32_t, Pixel16A_Copy, (uint8_t *dst, const uint8_t *src)) {
    *(uint16_t *)dst = *(const uint16_t *)src;
    dst[2] = src[2];
    return (uint32_t)dst;
}
