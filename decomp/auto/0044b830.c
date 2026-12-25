#include "../decomp.h"

/* copies bytes [src, end) to dst, advancing dst even when NULL; returns the final dst */
GAME_FN(0x44b830, STDCALL, uint32_t, Vector_CopyBytes, (uint8_t *src, uint8_t *end, uint8_t *dst)) {
    uint32_t out = (uint32_t)dst;
    while (src != end) {
        if (out != 0)
            *(uint8_t *)out = *src;
        out++;
        src++;
    }
    return out;
}
