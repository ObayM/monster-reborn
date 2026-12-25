#include "../types/duel.h"

/* no question, it's always the player who used it */
GAME_FN(0x593ca0, CDECLCALL, uint32_t, Ask_TargetOwner, (Effect *effect)) {
    CALL(Effect_PushTarget, effect, effect->player);
    return 1;
}
