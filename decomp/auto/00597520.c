#include "../types/duel.h"

GAME_FN(0x597520, CDECLCALL, uint32_t, Ask_DarkSpiritOfTheSilent, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x5f9);
    return CALL(Ask_PickTarget, effect, cause);
}
