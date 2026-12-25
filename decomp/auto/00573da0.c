#include "../decomp.h"

/* 5675c0 with a place on the table and the command's card */
GAME_FN(0x573da0, CDECLCALL, uint32_t, Command_573da0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, 0xa550a6) << 16 | GAME_VAR(uint16_t, 0xa550a4), place = Place_Card + (GAME_VAR(uint16_t, Event_Current) >> 15) * 0xd44 + GAME_VAR(uint8_t, 0xa550a2) * 0x90;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(CopyWord_5675c0, place, &card);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
