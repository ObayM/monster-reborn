#include "../decomp.h"

/* copies the dword range [first, last) to dest, skipping stores while dest is 0; returns advanced dest */
GAME_FN(0x44eeb0, STDCALL, uint32_t, DwordRangeCopy_44eeb0, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != 0) {
            *(uint32_t *)dest = *(uint32_t *)first;
        }
        first += 4;
        dest += 4;
    } while (first != last);
    return dest;
}
