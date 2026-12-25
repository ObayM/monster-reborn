#include "../types/net.h"

/* asks the other player over the network to pick a target for their card, a step at a time */
GAME_FN(0x5a8be0, CDECLCALL, uint32_t, Pending_AskTarget, (void)) {
    uint32_t cause = Pending_Cause ? ADDR(Pending_Cause) : 0;
    uint8_t step = NET.target_step;

    if (step == 2) CALL(Net_Send, NET_TARGET, &NET.card, sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = 0;
        NET.target_step = 1;
    }
    int32_t answer = CALL(Effect_AskTarget, &NET.card, cause);
    if (answer) {
        NET.card.flags = (NET.card.flags & ~1) | (answer > 0);
        NET.target_step++;
    }
    return 0;
}
