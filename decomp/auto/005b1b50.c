#include "../decomp.h"

/* 1 when the player recorded in the argument isn't the one whose turn it is */
GAME_FN(0x5b1b50, CDECLCALL, uint32_t, Cpu_IsOpponentsTurn, (uint8_t *p))
{
    uint16_t field = *(uint16_t *)(p + 2);
    uint16_t phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    return (field ^ phase) & 1;
}
