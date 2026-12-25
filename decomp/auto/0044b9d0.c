#include "../decomp.h"

/* stores a value into a global */
GAME_FN(0x44b9d0, CDECLCALL, uint32_t, Duel_SetSeed, (uint32_t v)) {
    Duel_Seed = v;
    return v;
}
