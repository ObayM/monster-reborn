#include "../decomp.h"

GAME_FN(0x44b9c0, CDECLCALL, uint32_t, Duel_GetSeed, (void)) {
    return Duel_Seed;
}
