#include "../types/duel.h"

/* Needs two targets on its own side of the table and one on the other side */
GAME_FN(0x5806c0, CDECLCALL, int32_t, CanUse_TwoProngedAttack, (Effect *effect)) {
    if ((int32_t)CALL(Effect_CountTargetsOf, effect, effect->player) < 2)
        return 0;
    return (int32_t)CALL(Effect_CountTargetsOf, effect, 1 - effect->player) >= 1 ? 2 : 0;
}
