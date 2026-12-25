#include "../decomp.h"

/* 16-bit element memmove with overlap handling */
GAME_FN(0x54c510, CDECLCALL, uint32_t, WideString_MoveChars, (uint32_t dst, uint32_t src, uint32_t count)) {
    uint32_t n = count;
    uint32_t d;
    uint32_t s;

    if (src < dst) {
        uint32_t srcEnd = src + n * 2u;
        if (dst < srcEnd) {
            d = dst + n * 2u;
            s = srcEnd;
            if (n != 0u) {
                do {
                    uint16_t v = *(uint16_t *)(s - 2u);
                    s -= 2u;
                    d -= 2u;
                    n -= 1u;
                    *(uint16_t *)d = v;
                } while (n != 0u);
            }
            return dst;
        }
    }

    d = dst;
    s = src;
    if (n != 0u) {
        do {
            uint16_t v = *(uint16_t *)s;
            s += 2u;
            *(uint16_t *)d = v;
            d += 2u;
            n -= 1u;
        } while (n != 0u);
    }
    return dst;
}
