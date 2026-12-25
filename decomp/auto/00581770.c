#include "../types/duel.h"

GAME_FN(0x581770, CDECLCALL, uint32_t, CanUse_SummonFromDeck, (Effect *effect)) {
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
