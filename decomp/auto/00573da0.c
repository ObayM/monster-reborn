#include "../decomp.h"

/* 5675c0 with a place on the table and the command's card */
GAME_FN(0x573da0, CDECLCALL, uint32_t, Command_573da0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg3) << 16 | GAME_VAR(uint16_t, Event_Arg2), place = Place_Card + (GAME_VAR(uint16_t, Event_Current) >> 15) * 0xd44 + GAME_VAR(uint8_t, Event_Arg1) * 0x90;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Card_Copy, place, &card);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
