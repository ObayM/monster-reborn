#include "../decomp.h"

GAME_FN(0x5b1310, CDECLCALL, uint32_t, Cpu_PickAttacker, (uint32_t player))
{
    return CALL(Cpu_PickAttack, player);
}
