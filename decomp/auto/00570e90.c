#include "../cards.h"

GAME_FN(0x570e90, CDECLCALL, uint32_t, Command_StartDamage, (void))
{
    uint8_t arg = (uint8_t)Event_Arg1;
    DUEL.phase.battle_step = BATTLE_STEP_FLIP_TARGET;
    DUEL.battle_substep = ~arg & 1;
    DUEL.flags |= 1;
    return END_COMMAND();
}
