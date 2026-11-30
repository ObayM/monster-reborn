#include "../decomp.h"

/* memmove: copies count bytes from src to dst, handling overlap; returns dst */
GAME_FN(0x5c38c0, CDECLCALL, uint32_t, memmove_5c38c0, (uint8_t *dst, const uint8_t *src, uint32_t count)) {
    uint32_t end = (uint32_t)src + count;
    if ((uint32_t)dst > (uint32_t)src && (uint32_t)dst < end) {
        uint32_t i = count;
        while (i != 0) {
            i--;
            dst[i] = src[i];
        }
    } else {
        uint32_t i;
        for (i = 0; i < count; i++) {
            dst[i] = src[i];
        }
    }
    return (uint32_t)dst;
}
