#include "../decomp.h"

/* Picks what the chosen monster attacks, 0 if nothing is worth it. */
GAME_FN(0x5b1320, CDECLCALL, uint32_t, Cpu_PickBattleTarget, (uint32_t p1, uint32_t p2)) {
    uint32_t r = CALL(Cpu_PickAttackTarget, p1, p2, 0, (uint16_t *)0xa579a6);
    uint16_t old = Cpu_Attack;
    uint16_t nv = (uint16_t)((old & 0xfffb) | ((r & 1) << 2));
    Cpu_Attack = nv;
    return r & 1;
}
