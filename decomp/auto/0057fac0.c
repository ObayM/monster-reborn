#include "../decomp.h"

GAME_FN(0x57fac0, CDECLCALL, uint32_t, CanUse_MutantMindmaster, (void)) {
    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    al &= 0x0e;
    return (al != 0x06) ? 1u : 0u;
}
