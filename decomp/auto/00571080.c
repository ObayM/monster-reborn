#include "../decomp.h"

GAME_FN(0x571080, CDECLCALL, uint32_t, Command_AddToBanished, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    if (card & 0xfff) CALL(Banished_AddCard, &card, 0);
    return Command_State &= ~0x4000u;
}
