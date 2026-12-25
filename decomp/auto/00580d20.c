#include "../types/duel.h"

/* whether there is another card in hand to discard, itself to leave that one out */
GAME_FN(0x580d20, CDECLCALL, uint32_t, CanUse_TributeToTheDoomed, (Effect *effect, uint32_t unused, uint32_t itself))
{
    return CALL(Hand_HasEnough, effect->player, 1, itself ? effect->id : 0, 0, 0) != 0;
}
