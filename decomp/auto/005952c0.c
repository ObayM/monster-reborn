#include "../decomp.h"

/* 5b3fa0 if the owner's bit is set, or else 593440 */
GAME_FN(0x5952c0, CDECLCALL, uint32_t, Effect_5952c0, (uint8_t *card, uint32_t a))
{
    if ((GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3) >> (card[2] & 1) & 1) return CALL(Cpu_AskTarget, card, a, 0x3f7);
    return CALL(sub_593440, card, a);
}
