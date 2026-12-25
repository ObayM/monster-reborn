#include "../decomp.h"

/* remembers the duel's random seed */
GAME_FN(0x44b9d0, CDECLCALL, uint32_t, Duel_SetSeed, (uint32_t seed)) {
    Duel_Seed = seed;
    return seed;
}
