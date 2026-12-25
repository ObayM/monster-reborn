#include "../types/duel.h"

GAME_FN(0x594810, CDECLCALL, uint64_t, Ask_RingOfDestruction, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL64(Cpu_AskTarget, effect, cause, 0x3ab);
    }
    return CALL64(Ask_PickTarget, effect, cause);
}
