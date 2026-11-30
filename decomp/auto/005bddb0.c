#include "../decomp.h"

/* random number in [0, n): uses rand()%n when sub_44baa0() < 1000, otherwise rand()*n/0x7fff */
GAME_FN(0x5bddb0, CDECLCALL, int32_t, Rand_Range_5bddb0, (int32_t n)) {
    int32_t r;
    if ((int32_t)CALL_CDECL(0x44baa0) < 1000) {
        r = (int32_t)CALL_CDECL(0x5c3c02);
        return r % n;
    }
    r = (int32_t)CALL_CDECL(0x5c3c02);
    return (int32_t)((uint32_t)r * (uint32_t)n) / 0x7fff;
}
