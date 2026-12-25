#include "../types/duel.h"

GAME_FN(0x5708d0, CDECLCALL, void, Card_PutAt, (uint32_t player, int32_t place, uint32_t flags, uint32_t *card)) {
    switch (place) {
    case PLACE_HAND:
        CALL(Hand_AddCard, player, card);
        break;
    case PLACE_FUSION:
        CALL(Fusion_AddCard, player, card);
        break;
    case PLACE_DECK:
        if (flags == 0) {
            CALL(Deck_AddOnTop, player, card);
        } else {
            CALL(Deck_AddAtBottom, player, card);
        }
        break;
    case PLACE_GRAVE:
        CALL(Grave_AddCard, card);
        break;
    case PLACE_BANISHED:
        CALL(Banished_AddCard, card, flags);
        break;
    default:
        if (place < PLACE_SPELL) {
            CALL(Place_PutMonster, player, place, card, (flags >> 8) & 0xff, flags & 0xff);
        } else {
            CALL(Place_PutSpell, player, place, card, flags & 0xff);
        }
        break;
    }
    if (((*card >> 12) & 1) == player && place != PLACE_GRAVE && place > PLACE_FIELD) {
        CALL(Prohibition_ForgetCard, card);
    }
}
