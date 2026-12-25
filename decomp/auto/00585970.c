#include "../types/duel.h"

/* Flipped up it gives 3000 life points, once it leaves the field it takes 5000 */
GAME_FN(0x585970, CDECLCALL, uint32_t, Run_TheImmortalOfThunder, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    if (effect->part == 2)
        return CALL(Player_LoseLife, effect->player, 5000) & 0xffff0000u;
    return CALL(Player_GainLife, effect->player, 3000) & 0xffff0000u;
}
