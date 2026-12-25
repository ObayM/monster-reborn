#include "../decomp.h"

GAME_FN(0x572fb0, CDECLCALL, uint32_t, Command_RemoveFromGrave, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Grave_RemoveCard, card >> 12 & 1, &card);
    return Command_State &= ~0x4000u;
}
