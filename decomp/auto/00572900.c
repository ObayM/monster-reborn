#include "../decomp.h"

/* a card goes on top of its owner's deck */
GAME_FN(0x572900, CDECLCALL, uint32_t, Command_AddOnDeck, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_AddOnTop, card >> 12 & 1, &card);
    CALL(Command_RefreshDeckTop, player);
    return Command_State &= ~0x4000u;
}
