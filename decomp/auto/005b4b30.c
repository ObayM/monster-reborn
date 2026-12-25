#include "../types/duel.h"

/* worth it when it hits more than one of its own machines */
GAME_FN(0x5b4b30, CDECLCALL, uint32_t, Cpu_WantsLimiterRemoval, (Effect *effect)) {
    return (int32_t)CALL(Effect_CountTargetsOf, effect, effect->player) > 1;
}
