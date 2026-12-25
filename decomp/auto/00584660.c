#include "../decomp.h"
#include "../types/duel.h"

GAME_FN(0x584660, CDECLCALL, uint32_t, Run_BlackPendant, (Effect *effect, uint32_t step)) {
    if (effect->part != 2)
        return CALL(Run_Equip, effect, step);

    return CALL(Player_TakeDamage, 1 - effect->player, 500) & 0xffff0000u;
}
