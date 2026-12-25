#include "../decomp.h"

GAME_FN(0x5b1b50, CDECLCALL, uint32_t, Cpu_IsOpponentsTurn, (uint8_t *p)) {
    uint16_t field = *(uint16_t *)(p + 2);
    uint16_t global = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    return (uint32_t)((field ^ global) & 1);
}
