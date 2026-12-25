#include "../decomp.h"

/* copies 3 bytes between possibly overlapping buffers, returning the destination */
GAME_FN(0x4b1740, THISCALL, uint32_t, Pixel24_CopyBytewise, (uint8_t *dst, uint8_t *src)) {
    volatile uint8_t *d = dst;
    const volatile uint8_t *s = src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return (uint32_t)dst;
}
