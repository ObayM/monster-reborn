#include "../types/duel.h"

GAME_FN(0x595310, CDECLCALL, uint32_t, Ask_EnemyController, (Effect *effect, uint32_t value))
{
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, value, 0x413);
    return CALL(Ask_PickTarget, effect, value);
}
