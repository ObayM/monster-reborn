#include "../decomp.h"

GAME_FN(0x573da0, CDECLCALL, uint32_t, Command_SetCard, (void))
{
    uint32_t card = Event_Arg3 << 16 | GAME_VAR(uint16_t, ADDR(Event_Arg2)), place = ADDR(Place_Card) + (GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15) * 0xd44 + GAME_VAR(uint8_t, ADDR(Event_Arg1)) * 0x90;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Card_Copy, place, &card);
    return Command_State &= ~0x4000u;
}
