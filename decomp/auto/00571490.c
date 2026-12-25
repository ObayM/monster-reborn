#include "../cards.h"

/* a card on the table goes to its owner's deck (or fusion pile) */
GAME_FN(0x571490, CDECLCALL, uint32_t, Command_PlaceToDeck, (void))
{
    uint32_t player = PLAYER, place = ARG(1);
    uint8_t *card = PLACE(player, place);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL(Place_ForgetHistory, player, place); CALL(Place_MoveToDeck, player, place); return END_COMMAND(); }
    CALL(Card_Copy, &MOVING, card);
    /* the token kinds don't get a flight animation */
    if (KIND(MOVING & 0xfff) < 0x780 || KIND(MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (place & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1;
        uint32_t pile = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_DECK;
        show_move(MOVING, from, SPOT(owner, pile, CALL(Card_IsFusion, MOVING & 0xfff) != 0));
    }
    return NEXT_STEP();
}
