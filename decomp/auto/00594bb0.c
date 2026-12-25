#include "../types/duel.h"

GAME_FN(0x594bb0, CDECLCALL, uint32_t, Ask_RemoveTrap, (Effect *effect, uint32_t target)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, target, 0x3ec);
    }
    return CALL(Ask_PickTarget, effect, target);
}
