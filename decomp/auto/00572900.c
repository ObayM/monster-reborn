#include "../decomp.h"

GAME_FN(0x572900, CDECLCALL, uint32_t, Command_AddOnDeck, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg2) << 16 | GAME_VAR(uint16_t, Event_Arg1), player = GAME_VAR(uint16_t, Event_Current) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_AddOnTop, card >> 12 & 1, &card);
    CALL(sub_408b20, player);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
