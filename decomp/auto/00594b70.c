#include "../types/duel.h"

/* the computer takes a random one of the opponent's */
GAME_FN(0x594b70, CDECLCALL, uint32_t, Ask_AnyTarget, (Effect *effect, uint32_t target)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, target, 0);
    }
    return CALL(Ask_PickTarget, effect, target);
}
