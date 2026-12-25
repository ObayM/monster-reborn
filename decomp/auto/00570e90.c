#include "../decomp.h"

/* starts phase 6 and ends the command */
GAME_FN(0x570e90, CDECLCALL, uint32_t, Command_570e90, (void))
{
    uint32_t phase = GAME_VAR(uint8_t, Duel_Phase) | 0x600;
    uint32_t flag = (~GAME_VAR(uint8_t, Event_Arg1) & 1) ^ (GAME_VAR(uint32_t, Duel_PhaseStep) & 0xff00);
    GAME_VAR(uint16_t, Duel_Phase) = phase;
    GAME_VAR(uint16_t, Duel_PhaseStep) = flag;
    GAME_VAR(uint32_t, Duel_Flags) |= 1;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
