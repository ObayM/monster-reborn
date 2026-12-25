#include "../decomp.h"

GAME_FN(0x5a8b00, CDECLCALL, uint32_t, Pending_AskCost, (void))
{
    uint32_t extra = GAME_VAR(uint16_t, Pending_Cause) ? Pending_Cause : 0;
    uint8_t step = GAME_VAR(uint8_t, Pending_CostStep);
    if (step == 2) CALL(Net_Send, 0xf092, 0xa58264, 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, Ask_CostStep) &= 0xff; GAME_VAR(uint16_t, Ask_TargetStep) &= 0xff; GAME_VAR(uint8_t, Pending_CostStep) = 1; }
    int32_t answer = CALL(Effect_AskCost, 0xa58264, extra);
    if (answer) { GAME_VAR(uint16_t, 0xa58266) = (GAME_VAR(uint16_t, 0xa58266) & 0x7fff) | (answer > 0) << 15; GAME_VAR(uint8_t, Pending_CostStep)++; }
    return 0;
}
