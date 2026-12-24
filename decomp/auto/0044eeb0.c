#include "../decomp.h"

/* copies dwords in [first,last) to dest while dest is nonzero; returns advanced dest */
GAME_FN(0x44eeb0, STDCALL, uint32_t, CopyDwordRange_44eeb0, (uint32_t first, uint32_t last, uint32_t dest)) {
    uint32_t remaining;

    if (first == last) {
        return dest;
    }

    remaining = last - first;
    do {
        if (dest != 0) {
            *(uint32_t *)dest = *(uint32_t *)first;
        }
        first += 4;
        dest += 4;
        remaining -= 4;
    } while (remaining != 0);

    return dest;
}
