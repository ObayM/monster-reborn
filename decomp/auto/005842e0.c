#include "../types/duel.h"

/* Robbin Goblin: the other player discards a card at random */
GAME_FN(0x5842e0, CDECLCALL, uint32_t, Run_DiscardRandom, (Effect *effect)) {
    if ((uint16_t)CALL(Card_Kind, effect->id) == KIND_ROBBIN_GOBLIN) {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id != effect->id)
            return 0;
    }

    if (effect->part == 1)      /* only the lasting effect asks for the discard */
        return CALL(Question_DiscardRandom, 1 - effect->player, 1, 1) & 0xffff0000u;

    return 0;
}
