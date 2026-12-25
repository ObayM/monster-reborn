#include "../decomp.h"

/* 5690d0 with the command's player and card */
GAME_FN(0x572410, CDECLCALL, uint32_t, Command_572410, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg2) << 16 | GAME_VAR(uint16_t, Event_Arg1), player = GAME_VAR(uint16_t, Event_Current) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Table_FindAndRemove, player, &card);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
