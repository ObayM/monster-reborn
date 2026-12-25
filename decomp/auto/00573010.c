#include "../cards.h"

/* the top card of the graveyard goes back to the deck, or to the fusion deck if it is a fusion monster */
GAME_FN(0x573010, CDECLCALL, uint32_t, Command_GraveIntoDeck, (void))
{
    uint32_t player = PLAYER;
    if (STEP) return STATE & 0xff;

    uint16_t *count = &COUNT(player, 6);
    if (!(*count & 0xff)) return END_COMMAND();

    CALL(Card_Copy, &MOVING, CALL(Card_At, player, PLACE_GRAVE, (*count & 0xff) - 1));
    uint16_t from = SPOT(player, PLACE_GRAVE, *count - 1) | 0x8000;
    uint32_t place = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_DECK;
    CALL(Card_TakeAway, player, PLACE_GRAVE, (*count & 0xff) - 1);
    CALL(Card_PutAt, player, place, 0, &MOVING);
    return show_move(MOVING, from, SPOT(player, place, 0));
}
