#include "../decomp.h"

GAME_FN(0x573720, CDECLCALL, uint32_t, Command_RemoveFromHand, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Hand_RemoveCard, player, &card);
    return Command_State &= ~0x4000u;
}
