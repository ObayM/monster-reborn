#include "../decomp.h"

/* no question, it's always the player who used it */
GAME_FN(0x593ca0, CDECLCALL, uint32_t, Ask_TargetOwner, (uint8_t *param_1)) {
    CALL(Effect_PushTarget, param_1, (uint32_t)(param_1[2] & 1));
    return 1;
}
