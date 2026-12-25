#include "../cards.h"

/* a card on the table goes to its owner's hand (or fusion pile) */
GAME_FN(0x571250, CDECLCALL, uint32_t, Command_PlaceToHand, (void))
{
    uint32_t player = PLAYER, place = ARG(1);
    uint8_t *card = PLACE(player, place);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL(Place_MoveToHand, player, place); return END_COMMAND(); }
    CALL(Card_Copy, &MOVING, card);
    CALL(Place_ForgetHistory, player, place);
    /* the token kinds don't get a flight animation */
    if (KIND(MOVING & 0xfff) < 0x780 || KIND(MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (place & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1;
        uint32_t pile = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_HAND;
        uint32_t index = CALL(Card_IsFusion, MOVING & 0xfff) ? 1 : COUNT(owner, 4);
        show_move(MOVING, from, PILE_SPOT(owner, pile, index));
    }
    return NEXT_STEP();
}
