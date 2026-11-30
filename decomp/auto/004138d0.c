#include "../decomp.h"

/* copies the dword at src into dst, if dst is non-NULL */
GAME_FN(0x4138d0, CDECLCALL, void, sub_4138d0, (uint32_t *dst, uint32_t *src)) {
    if (dst != 0) {
        *dst = *src;
    }
}
