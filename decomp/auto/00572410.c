#include "../cards.h"

/* takes the card named in the command's arguments out of its owner's deck */
GAME_FN(0x572410, CDECLCALL, uint32_t, Command_RemoveFromDeck, (void))
{
    uint32_t card = GAME_VAR(uint32_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_RemoveCard, player, &card);
    return END_COMMAND();
}
