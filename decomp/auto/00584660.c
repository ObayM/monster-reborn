#include "../types/duel.h"

/* As an effect of its own, the Black Pendant costs the other player 500 life points */
GAME_FN(0x584660, CDECLCALL, uint32_t, Run_BlackPendant, (Effect *effect, uint32_t step)) {
    if (effect->part != 2)
        return CALL(Run_Equip, effect, step);

    return CALL(Player_TakeDamage, 1 - effect->player, 500) & 0xffff0000u;
}
