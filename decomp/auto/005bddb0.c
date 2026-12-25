#include "../decomp.h"

/* random number in [0, n): uses rand()%n when Duel_GetVersion() < 1000, otherwise rand()*n/0x7fff */
GAME_FN(0x5bddb0, CDECLCALL, int32_t, Rand_Range, (int32_t n)) {
    if ((int32_t)CALL(Duel_GetVersion) < 1000) {
        int32_t r = (int32_t)CALL(Rand_Next);
        return r % n;
    }
    int32_t r = (int32_t)CALL(Rand_Next);
    return (int32_t)((uint32_t)r * (uint32_t)n) / 0x7fff;
}
