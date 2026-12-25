#include "../decomp.h"

/* calls 5b7c50 and 5b8210, then ends the command */
GAME_FN(0x570dd0, CDECLCALL, uint32_t, Command_570dd0, (void))
{
    CALL(Battle_CalcStats, 0);
    CALL(Battle_CalcResult, 0);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
