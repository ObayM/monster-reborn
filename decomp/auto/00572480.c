#include "../cards.h"

/* a card from the deck is put straight into a monster zone */
GAME_FN(0x572480, CDECLCALL, uint32_t, Command_DeckToPlace, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP;
    int zone = ARG(3);
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) { CALL(Place_PutMonster, player, zone, &MOVING, 0, 1); return END_COMMAND(); }
    if (!CALL(Deck_RemoveCard, player, &card)) return END_COMMAND();
    CALL(Card_Copy, &MOVING, &card);
    int row = zone < 10 ? zone / 5 * 5 : zone;
    show_move(MOVING, player | 0x801a, ((zone % 5 | 0xfe00) << 5 | (row & 0x1f)) << 1 | player);
    return NEXT_STEP();
}
