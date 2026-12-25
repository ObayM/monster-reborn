#include "../decomp.h"

GAME_FN(0x56f690, CDECLCALL, uint32_t, Monster_Attack, (uint32_t player, uint32_t place)) {
    uint32_t stats[3];
    CALL(Monster_CalcStats, player, place, stats);
    return stats[1];
}
