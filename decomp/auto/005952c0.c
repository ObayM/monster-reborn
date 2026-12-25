#include "../decomp.h"

GAME_FN(0x5952c0, CDECLCALL, uint32_t, Ask_TargetStats, (uint8_t *card, uint32_t a))
{
    if ((GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3) >> (card[2] & 1) & 1) return CALL(Cpu_AskTarget, card, a, 0x3f7);
    return CALL(Ask_PickTarget, card, a);
}
