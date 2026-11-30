#include "../decomp.h"

/* strcpy: copies a NUL-terminated string, byte-by-byte until src is 4-aligned then word-at-a-time */
GAME_FN(0x5c91b0, CDECLCALL, void *, strcpy_5c91b0, (uint8_t *dst, const uint8_t *src)) {
    uint8_t *d = dst;

    while (((uint32_t)src & 3) != 0) {
        uint8_t b = *src++;
        if (b == 0) {
            *d = 0;
            return dst;
        }
        *d++ = b;
    }

    for (;;) {
        uint32_t w = *(const uint32_t *)src;
        src += 4;
        if (((w ^ 0xffffffffu ^ (w + 0x7efefeffu)) & 0x81010100u) != 0) {
            if ((uint8_t)w == 0) {
                *d = 0;
                return dst;
            }
            if ((uint8_t)(w >> 8) == 0) {
                *(uint16_t *)d = (uint16_t)w;
                return dst;
            }
            if ((w & 0xff0000u) == 0) {
                *(uint16_t *)d = (uint16_t)w;
                d[2] = 0;
                return dst;
            }
            if ((w & 0xff000000u) == 0) {
                *(uint32_t *)d = w;
                return dst;
            }
        }
        *(uint32_t *)d = w;
        d += 4;
    }
}
