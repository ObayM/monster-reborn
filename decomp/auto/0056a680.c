#include "../types/duel.h"

GAME_FN(0x56a680, CDECLCALL, uint32_t, Place_MoveToHand, (uint32_t player, uint32_t place)) {
    Card *card = &PLACE_OF(player, place)->card;

    if (CALL(Card_IsFusion, card->id) == 0) {
        CALL(Hand_AddCard, card->owner, card);
    } else {
        CALL(Fusion_AddCard, card->owner, card);
    }

    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}
