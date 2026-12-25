#include "../decomp.h"

/* 56c640 with the command's card, if there is one */
GAME_FN(0x571080, CDECLCALL, uint32_t, Command_571080, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg2) << 16 | GAME_VAR(uint16_t, Event_Arg1);
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    if (card & 0xfff) CALL(Banished_AddCard, &card, 0);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
