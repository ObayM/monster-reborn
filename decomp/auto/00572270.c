#include "../cards.h"

/* puts a card from its owner's hand on top of the deck */
GAME_FN(0x572270, CDECLCALL, uint32_t, Command_572270, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP, state = STATE;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step > 1) { END_COMMAND(); return card; }
    if (!CALL(Table_FindAndRemove, card >> 12 & 1, &card)) return END_COMMAND();
    CALL(sub_56cef0, player, &card);
    show_move(card, player | 0x1a, PILE_SPOT(player, 0xb, COUNT(player, 4) - 1));
    return NEXT_STEP();
}
