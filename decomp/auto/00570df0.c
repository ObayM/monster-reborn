#include "../decomp.h"

/* starts phase 0xc and ends the command */
GAME_FN(0x570df0, CDECLCALL, uint32_t, Command_570df0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, Event_Arg1);
    uint8_t turn = GAME_VAR(uint8_t, Duel_Phase);
    if (!(turn & 0x10) || !((GAME_VAR(uint8_t, Duel_Seats) ^ turn) & 1)) { GAME_VAR(uint16_t, Player_Attackers) = 0; GAME_VAR(uint16_t, 0xa56ab2) = 0; if (card) { uint32_t id = CALL(Card_FromKind, 0x246); CALL(sub_56aca0, 0xb00 | (GAME_VAR(uint8_t, Duel_Phase) & 1), id, 1); } GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00; GAME_VAR(uint16_t, Duel_Phase) = GAME_VAR(uint8_t, Duel_Phase) | 0xc00; }
    GAME_VAR(uint32_t, Duel_Flags) &= ~3u;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
