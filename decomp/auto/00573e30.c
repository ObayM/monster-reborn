#include "../cards.h"

/* A card leaves the table for the graveyard, or for the banished cards */
GAME_FN(0x573e30, CDECLCALL, uint32_t, Command_PlaceToGrave, (void))
{
    uint32_t player = PLAYER;
    uint32_t place = ARG(1);
    uint32_t banished = ARG(2);
    if (STEP)
        return END_COMMAND();
    uint32_t *card_word = (uint32_t *)CALL(Card_At, player, place, 0);
    *card_word = (*card_word & ~0x80000u) | 0x100000;
    Place *spot = PLACE_OF(player, place);
    if (player == spot->card.owner && (int32_t)place < 5
        && (KIND(spot->card.id) < 0x780 || KIND(spot->card.id) > 0x783) && !banished)
        PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1u << PLAYER_FLAG_LOST_MONSTER;
    CALL(Card_Copy, &MOVING, spot);
    CALL(Place_MoveToGraveOrBanished, player, place, banished);
    uint16_t from = (FIELD(uint8_t, spot, 6) << 8 | (place & 0xff)) << 6 | player;
    uint16_t to = ((banished ? PLACE_BANISHED : PLACE_GRAVE) | 0xc020) << 1 | (MOVING >> 12 & 1);
    show_move(MOVING, from, to);
    return NEXT_STEP();
}
