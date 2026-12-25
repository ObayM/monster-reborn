#include "../decomp.h"

GAME_FN(0x5b2620, CDECLCALL, uint32_t, Cpu_IsOwnTurn, (uint8_t *p)) {
    uint32_t b = GAME_VAR(uint8_t, Duel_Phase) & 1u;
    uint32_t w = *(uint16_t *)(p + 2);
    return ((~w) & 1u) ^ b;
}
