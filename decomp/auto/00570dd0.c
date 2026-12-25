#include "../cards.h"

GAME_FN(0x570dd0, CDECLCALL, uint32_t, Command_CalcBattle, (void))
{
    CALL(Battle_CalcStats, 0);
    CALL(Battle_CalcResult, 0);
    return END_COMMAND();
}
