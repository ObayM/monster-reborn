#include "../types/battle.h"

/* takes a card out of wherever it lies */
GAME_FN(0x570790, CDECLCALL, void, Card_TakeAway, (uint32_t player, uint32_t zone, int32_t idx)) {
    Card *card = (Card *)CALL(Card_At, player, zone, idx);
    switch (zone) {
    case PLACE_HAND:
        CALL(Hand_EmptySlot, player, idx);
        CALL(Hand_CloseGaps, player);
        return;
    case PLACE_FUSION:
        CALL(Fusion_RemoveCard, player, card);
        return;
    case PLACE_DECK:
        CALL(Deck_RemoveCard, player, card);
        return;
    case PLACE_GRAVE:
        CALL(Grave_RemoveCard, player, card);
        CALL(Prohibition_ForgetCard, &card->word);
        return;
    case PLACE_BANISHED:
        CALL(Banished_RemoveCard, player, card);
        return;
    }

    int32_t place = (int32_t)(zone + (uint32_t)idx);
    if (place <= PLACE_FIELD) {
        CALL(Place_DropLinks, player, place);
        CALL(MemZero, PLACE_OF(player, (uint32_t)place), 0x90);
        Place_Leaving &= ~(1u << ((player * 16 + place) & 31));
        return;
    }

    Place *copy = &BATTLE.target_copy;
    if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
        copy = &BATTLE.attacker_copy;
    CALL(MemZero, copy, 0x90);
}
