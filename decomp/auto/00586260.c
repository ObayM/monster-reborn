#include "../types/duel.h"

/* Unless it is negated, the other player draws three cards */
GAME_FN(0x586260, CDECLCALL, uint32_t, Run_HirosShadowScout, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    return CALL(Player_DrawCards, 1u - effect->player, 3, 1) & 0xffff0000u;
}
