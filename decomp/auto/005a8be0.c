#include "../decomp.h"

GAME_FN(0x5a8be0, CDECLCALL, uint32_t, Pending_AskTarget, (void))
{
    uint32_t extra = GAME_VAR(uint16_t, Pending_Cause) ? Pending_Cause : 0;
    uint8_t step = GAME_VAR(uint8_t, Pending_TargetStep);
    if (step == 2) CALL(Net_Send, 0xf082, 0xa58264, 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, Ask_TargetStep) = 0; GAME_VAR(uint8_t, Pending_TargetStep) = 1; }
    int32_t answer = CALL(Effect_AskTarget, 0xa58264, extra);
    if (answer) { GAME_VAR(uint16_t, 0xa58268) = (GAME_VAR(uint16_t, 0xa58268) & ~1) | (answer > 0); GAME_VAR(uint8_t, Pending_TargetStep)++; }
    return 0;
}
