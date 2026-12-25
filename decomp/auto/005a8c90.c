#include "../decomp.h"

GAME_FN(0x5a8c90, CDECLCALL, uint32_t, Pending_RunEffect, (void))
{
    uint32_t two = GAME_VAR(uint8_t, Pending_HasCause) & 1;
    uint8_t step = GAME_VAR(uint8_t, Pending_RunStep);
    if (step == 2) CALL(Net_Send, 0xf073, 0xa58264, (two + 1) * 0x14);
    if (step >= 2) return 1;
    if (!step) { GAME_VAR(uint16_t, Ask_RunStep) = 0x80; GAME_VAR(uint8_t, Pending_RunStep) = 1; }
    GAME_VAR(uint8_t, Ask_RunStep) = CALL(Effect_Run, 0xa58264, two ? Pending_Cause : 0);
    if (!GAME_VAR(uint8_t, Ask_RunStep)) GAME_VAR(uint8_t, Pending_RunStep)++;
    return 0;
}
