#include "../types/cpu.h"

/* Picks what the chosen monster attacks, 0 if nothing is worth it. */
GAME_FN(0x5b1320, CDECLCALL, uint32_t, Cpu_PickBattleTarget, (uint32_t player, uint32_t attacker)) {
    uint32_t target = CALL(Cpu_PickAttackTarget, player, attacker, 0, &CPU_PLAN.attack.word);
    CPU_PLAN.attack.is_found = target & 1;
    return target & 1;
}
