#include "../decomp.h"

GAME_FN(0x570dd0, CDECLCALL, uint32_t, Command_CalcBattle, (void))
{
    CALL(Battle_CalcStats, 0);
    CALL(Battle_CalcResult, 0);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
