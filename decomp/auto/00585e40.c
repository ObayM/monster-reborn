#include "../types/duel.h"

/* Needle Worm: the other player's top five deck cards go to the graveyard */
GAME_FN(0x585e40, CDECLCALL, uint32_t, Run_NeedleWorm, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    return CALL(Deck_DiscardTop, 1 - effect->player, 5, 1) & 0xffff0000u;
}
