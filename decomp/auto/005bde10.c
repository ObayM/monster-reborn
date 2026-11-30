#include "../decomp.h"

/* memcpy-style forward copy: dwords first, then the remaining bytes; returns the byte count (EAX at ret) */
GAME_FN(0x5bde10, CDECLCALL, uint32_t, MemCopy_5bde10, (uint32_t *dst, uint32_t *src, uint32_t n)) {
    uint32_t cnt = n >> 2;
    while (cnt != 0) {
        *dst = *src;
        src++;
        dst++;
        cnt--;
    }
    uint8_t *d = (uint8_t *)dst;
    uint8_t *s = (uint8_t *)src;
    cnt = n & 3;
    while (cnt != 0) {
        *d = *s;
        s++;
        d++;
        cnt--;
    }
    return n;
}
