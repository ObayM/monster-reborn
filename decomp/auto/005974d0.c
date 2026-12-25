#include "../types/duel.h"

/* the computer takes a random one of its own */
GAME_FN(0x5974d0, CDECLCALL, uint32_t, Ask_OwnTarget, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x430);
    return CALL(Ask_PickTarget, effect, cause);
}
