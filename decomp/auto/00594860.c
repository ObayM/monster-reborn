#include "../types/duel.h"

GAME_FN(0x594860, CDECLCALL, uint32_t, Ask_Copycat, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, cause, 0x4de);
    }
    return CALL(Ask_PickTarget, effect, cause);
}
