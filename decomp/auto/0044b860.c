#include "../decomp.h"

/* fills dst[0..count-1] with the byte at *src (src is not advanced); skips writes when dst is NULL */
GAME_FN(0x44b860, STDCALL, void, Vector_FillBytes, (uint8_t *dst, uint32_t count, const uint8_t *src)) {
    if (count != 0) {
        do {
            if (dst != NULL) {
                *dst = *src;
            }
            dst++;
            count--;
        } while (count != 0);
    }
}
