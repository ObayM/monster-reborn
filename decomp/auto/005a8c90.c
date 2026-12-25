#include "../types/net.h"

/* runs the other player's effect over the network, a step at a time */
GAME_FN(0x5a8c90, CDECLCALL, uint32_t, Pending_RunEffect, (void)) {
    uint32_t has_cause = NET.has_cause;
    uint8_t step = NET.run_step;

    if (step == 2) CALL(Net_Send, NET_EFFECT_DONE, &NET.card, (has_cause + 1) * sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = 0x80;
        NET.run_step = 1;
    }
    Ask_RunStep = CALL(Effect_Run, &NET.card, has_cause ? ADDR(Pending_Cause) : 0);
    if (!Ask_RunStep) NET.run_step++;
    return 0;
}
