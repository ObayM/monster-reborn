#include "../types/duel.h"

/* no question, it's always the other player */
GAME_FN(0x593cc0, CDECLCALL, uint32_t, Ask_TargetOpponent, (Effect *effect)) {
    CALL(Effect_PushTarget, effect, 1u - effect->player);
    return 1;
}
