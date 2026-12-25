#include "../types/duel.h"

GAME_FN(0x593ba0, CDECLCALL, uint32_t, Ask_StopDefense, (Effect *effect, uint32_t arg)) {
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, arg, 0x13f);
    return CALL(Ask_PickTarget, effect, arg);
}
