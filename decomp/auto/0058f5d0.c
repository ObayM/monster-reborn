#include "../types/duel.h"

/* Magic Crusher: with a target set and its card still in place, the other player takes 500 damage */
GAME_FN(0x58f5d0, CDECLCALL, uint32_t, Run_TypeZeroMagicCrusher, (Effect *effect)) {
    if (effect->negated) return 0;

    Place *place = PLACE_OF(effect->player, effect->place);
    if (place->card.id != effect->id || effect->targets[0] == 0) return 0;

    uint32_t result = CALL(Player_TakeDamage, 1 - effect->player, 500);
    return result & 0xffff0000u;
}
