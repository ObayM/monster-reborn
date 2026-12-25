#include "../types/duel.h"

GAME_FN(0x582040, CDECLCALL, uint32_t, CanUse_MysticBox, (Effect *effect)) {
    if (CALL(Effect_CountTargetsOf, effect, 1 - effect->player) == 0)
        return 0;
    return CALL(Effect_CountTargetsOf, effect, effect->player) != 0 ? 2 : 0;
}
