#include "../decomp.h"

/* fills count bytes at dst with *src (src is not advanced); skips the writes when dst is NULL */
GAME_FN(0x44b860, STDCALL, void, Vector_FillBytes, (uint8_t *dst, uint32_t count, const uint8_t *src)) {
    while (count != 0) {
        if (dst != NULL)
            *dst = *src;
        dst++;
        count--;
    }
}
