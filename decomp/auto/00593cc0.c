#include "../decomp.h"

/* no question, it's always the other player */
GAME_FN(0x593cc0, CDECLCALL, uint32_t, Ask_TargetOpponent, (uint8_t *param_1)) {
    uint32_t edx = 1u - ((uint32_t)FIELD(uint8_t, param_1, 2) & 1u);
    CALL(Effect_PushTarget, param_1, edx);
    return 1;
}
