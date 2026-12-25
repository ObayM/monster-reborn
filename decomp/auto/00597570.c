#include "../types/duel.h"

GAME_FN(0x597570, CDECLCALL, uint32_t, Ask_SpellOrTrap, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x1d4);
    return CALL(Ask_PickTarget, effect, cause);
}
