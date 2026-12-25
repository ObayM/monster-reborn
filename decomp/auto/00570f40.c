#include "../decomp.h"

/* starts phase 0xb, 56c180 for a card on the table, and ends the command */
GAME_FN(0x570f40, CDECLCALL, uint32_t, Command_570f40, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15, place = GAME_VAR(uint16_t, Event_Arg1);
    uint8_t turn = GAME_VAR(uint8_t, Duel_Phase);
    if (!(turn & 0x10) || !((GAME_VAR(uint8_t, Duel_Seats) ^ turn) & 1)) { GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00; GAME_VAR(uint16_t, Duel_Phase) = turn | 0xb00; }; CALL(Monster_MarkAttacked, player, place);
    GAME_VAR(uint32_t, Duel_Flags) &= ~2u;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
