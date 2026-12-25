#include "../decomp.h"

/* 56c870 with the command's card */
GAME_FN(0x572fb0, CDECLCALL, uint32_t, Command_572fb0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg2) << 16 | GAME_VAR(uint16_t, Event_Arg1);
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(sub_56c870, card >> 12 & 1, &card);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
