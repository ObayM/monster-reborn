#include "../decomp.h"

GAME_FN(0x570ee0, CDECLCALL, uint32_t, Command_FlipEffects, (void))
{
    CALL(Battle_CalcStats, 0);
    GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00;
    GAME_VAR(uint16_t, Duel_Phase) = GAME_VAR(uint8_t, Duel_Phase) | 0x900;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
