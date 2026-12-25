#include "../decomp.h"

/* memmove: forward copy unless dst lies inside (src, src+n), then backward; returns dst */
GAME_FN(0x5c6110, CDECLCALL, void *, Memory_MoveBlock, (void *dst, const void *src, uint32_t n)) {
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const volatile uint8_t *s = (const volatile uint8_t *)src;
    uint32_t end = (uint32_t)src + n;
    if ((uint32_t)dst > (uint32_t)src && (uint32_t)dst < end) {
        uint32_t i = n;
        while (i != 0) {
            i--;
            d[i] = s[i];
        }
    } else {
        uint32_t i;
        for (i = 0; i < n; i++) {
            d[i] = s[i];
        }
    }
    return dst;
}
