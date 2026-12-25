#include "../types/duel.h"

GAME_FN(0x56a700, CDECLCALL, uint32_t, Place_MoveToDeck, (uint32_t player, int32_t place)) {
    Card *card = &PLACE_OF(player, place)->card;

    if (CALL(Card_IsFusion, card->id) == 0) {
        CALL(Deck_AddOnTop, card->owner, card);
    } else {
        CALL(Fusion_AddCard, card->owner, card);
    }

    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}
