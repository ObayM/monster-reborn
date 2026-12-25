#include "../decomp.h"

/* random number in [0, n): uses rand()%n when Duel_GetVersion() < 1000, otherwise rand()*n/0x7fff */
GAME_FN(0x5bddb0, CDECLCALL, int32_t, Rand_Range, (int32_t n)) {
    int32_t r;
    if ((int32_t)CALL(Duel_GetVersion) < 1000) {
        r = (int32_t)CALL(rand_5c3c02);
        return r % n;
    }
    r = (int32_t)CALL(rand_5c3c02);
    return (int32_t)((uint32_t)r * (uint32_t)n) / 0x7fff;
}
