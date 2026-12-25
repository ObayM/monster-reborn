#include "../cards.h"

GAME_FN(0x572270, CDECLCALL, uint32_t, Command_DeckToHand, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP, state = STATE;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step > 1) {
        END_COMMAND();
        return card;
    }
    if (!CALL(Deck_RemoveCard, card >> 12 & 1, &card)) return END_COMMAND();
    CALL(Hand_AddCard, player, &card);
    show_move(card, player | PLACE_DECK << 1, PILE_SPOT(player, PLACE_HAND, COUNT(player, 4) - 1));
    return NEXT_STEP();
}
