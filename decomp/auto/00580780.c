#include "../types/duel.h"

/* a card that draws: the deck has to hold as many cards as it draws */
GAME_FN(0x580780, CDECLCALL, uint32_t, CanUse_DrawCards, (const Effect *effect)) {
    int need;
    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_GRACEFUL_CHARITY: need = 3; break;
    case KIND_POT_OF_GREED:     need = 2; break;
    default:                    need = 1; break;
    }

    uint32_t player = effect->by_other ^ effect->player;
    return PLAYER_OF(player)->deck_count >= need;
}
