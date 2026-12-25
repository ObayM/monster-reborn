#include "../decomp.h"

GAME_FN(0x582080, CDECLCALL, uint32_t, CanUse_SoulExchange, (void)) {
    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    al &= 0x0e;
    return (al == 0x04) ? 1u : 0u;
}
