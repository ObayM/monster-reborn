#include "../types/duel.h"

/* costs life points, and the other player has to hold a card */
GAME_FN(0x5814d0, CDECLCALL, uint32_t, CanUse_PayAgainstHand, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t cost = CALL(Card_LifeCost, player, effect->id);
    if ((int32_t)PLAYER_OF(player)->life <= (int32_t)cost)
        return 0;
    return PLAYER_OF(~player & 1)->hand_count != 0;
}
