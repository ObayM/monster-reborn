#include "../types/duel.h"

/* counts the targets the other player has picked for this effect */
GAME_FN(0x5b4860, CDECLCALL, uint32_t, Cpu_HasOpponentsTarget, (Effect *effect)) {
    return (int32_t)CALL(Effect_CountTargetsOf, effect, effect->player ^ 1) > 0;
}
