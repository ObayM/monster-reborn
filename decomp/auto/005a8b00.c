#include "../types/net.h"

/* asks the other player over the network to pay the cost of their card, a step at a time */
GAME_FN(0x5a8b00, CDECLCALL, uint32_t, Pending_AskCost, (void)) {
    uint32_t cause = Pending_Cause ? ADDR(Pending_Cause) : 0;
    uint8_t step = NET.cost_step;

    if (step == 2) CALL(Net_Send, NET_COST, &NET.card, sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        Ask_CostStep &= 0xff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;
        NET.cost_step = 1;
    }
    int32_t answer = CALL(Effect_AskCost, &NET.card, cause);
    if (answer) {
        NET.card.cost_paid = answer > 0;
        NET.cost_step++;
    }
    return 0;
}
