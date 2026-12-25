#include "../decomp.h"

/* the other side's attack minus its own is more than its life points */
GAME_FN(0x5b3d30, CDECLCALL, uint32_t, Cpu_WouldLoseNextTurn, (uint32_t param)) {
    uint32_t r1 = CALL(Cpu_SumAttack, param, param);
    uint32_t r2 = CALL(Cpu_SumAttack, param, 1u - param);
    uint32_t diff = r2 - r1;
    uint16_t threshold = (&GAME_VAR(uint16_t, Player_LifePoints))[(param & 1u) * 0x6a2u];
    return (int32_t)diff >= (int32_t)threshold;
}
