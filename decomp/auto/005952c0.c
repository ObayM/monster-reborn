#include "../types/duel.h"

GAME_FN(0x5952c0, CDECLCALL, uint32_t, Ask_TargetStats, (Effect *effect, uint32_t value))
{
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, value, 0x3f7);
    return CALL(Ask_PickTarget, effect, value);
}
