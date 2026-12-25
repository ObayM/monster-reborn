#include "../types/duel.h"

/* the other side's attack minus its own is more than its life points */
GAME_FN(0x5b3d30, CDECLCALL, uint32_t, Cpu_WouldLoseNextTurn, (uint32_t player)) {
    uint32_t own = CALL(Cpu_SumAttack, player, player);
    uint32_t other = CALL(Cpu_SumAttack, player, 1 - player);
    return (int32_t)(other - own) >= (int32_t)PLAYER_OF(player)->life;
}
