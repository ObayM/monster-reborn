#include "../decomp.h"

/* a card from the command's arguments goes straight to its owner's graveyard */
GAME_FN(0x573270, CDECLCALL, uint32_t, Command_PutInGrave, (void))
{
    uint32_t word = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t card = (word & 0xfffff000) | (CALL(Card_FromKind, word & 0xfff) & 0xfff);
    CALL(Grave_AddCard, &card);
    return Command_State &= ~0x4000u;
}
