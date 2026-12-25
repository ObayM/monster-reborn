#include "../decomp.h"

GAME_FN(0x594810, CDECLCALL, uint64_t, Ask_RingOfDestruction, (uint32_t arg1, uint32_t arg2)) {
    uint32_t selector = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
    uint32_t shift = (uint32_t)*(uint8_t *)(arg1 + 2u) & 1u;

    if (((selector >> (shift & 31u)) & 1u) != 0) {
        return CALL64(Cpu_AskTarget, arg1, arg2, 0x3ab);
    }
    return CALL64(Ask_PickTarget, arg1, arg2);
}
