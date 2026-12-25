#include "../decomp.h"

GAME_FN(0x570e90, CDECLCALL, uint32_t, Command_StartDamage, (void))
{
    uint32_t phase = Duel_Phase | 0x600;
    uint32_t flag = (~GAME_VAR(uint8_t, ADDR(Event_Arg1)) & 1) ^ (GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xff00);
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = phase;
    Duel_PhaseStep = flag;
    Duel_Flags |= 1;
    return Command_State &= ~0x4000u;
}
