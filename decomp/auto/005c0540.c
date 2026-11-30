#include "../decomp.h"

/* fills count dwords at dst with value, returns pointer past the end */
GAME_FN(0x5c0540, CDECLCALL, uint32_t *, MemFill32_5c0540, (uint32_t *dst, uint32_t value, int32_t count)) {
    uint32_t n = (uint32_t)count;
    uint32_t *p = dst;
    if (n == 0) {
        return dst;
    }
    while (n != 0) {
        *p++ = value;
        n--;
    }
    return dst + count;
}
