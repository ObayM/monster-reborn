/* Memory move */
#include "../decomp.h"

/* memmove: copies count bytes from src to dst, handling overlap; returns dst */
GAME_FN(0x5c38c0, CDECLCALL, uint32_t, Mem_MoveBytes, (uint8_t *dst, const uint8_t *src, uint32_t count)) {
    if ((uint32_t)dst > (uint32_t)src && (uint32_t)dst < (uint32_t)src + count) {
        uint32_t i = count;
        while (i != 0) {
            i--;
            dst[i] = src[i];
        }
    } else {
        for (uint32_t i = 0; i < count; i++)
            dst[i] = src[i];
    }
    return (uint32_t)dst;
}

/* memmove: forward copy unless dst lies inside (src, src+n), then backward; returns dst */
GAME_FN(0x5c6110, CDECLCALL, void *, Memory_MoveBlock, (void *dst, const void *src, uint32_t n)) {
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const volatile uint8_t *s = (const volatile uint8_t *)src;
    if ((uint32_t)dst > (uint32_t)src && (uint32_t)dst < (uint32_t)src + n) {
        uint32_t i = n;
        while (i != 0) {
            i--;
            d[i] = s[i];
        }
    } else {
        for (uint32_t i = 0; i < n; i++) {
            d[i] = s[i];
        }
    }
    return dst;
}

/* the C library's memset */
GAME_FN(0x5c9b50, CDECLCALL, uint8_t *, Crt_MemSet, (uint8_t *to, uint8_t c, uint32_t size)) {
    for (uint32_t i = 0; i < size; i++) to[i] = c;
    return to;
}
