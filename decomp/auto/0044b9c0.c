#include "../decomp.h"

/* returns the global value at Duel_Seed */
GAME_FN(0x44b9c0, CDECLCALL, uint32_t, Duel_GetSeed, (void)) {
    return Duel_Seed;
}
