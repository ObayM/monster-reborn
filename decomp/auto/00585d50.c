#include "../types/duel.h"

/* Puts the effect's first target back into its owner's hand. */
GAME_FN(0x585d50, CDECLCALL, uint16_t, Run_ReturnTargetToHand, (Effect *effect)) {
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target))
        return 0;
    uint32_t player = target & 0xff;
    uint32_t place = target >> 8 & 0xff;
    if (PLACE_OF(player, place)->card.id != 0)
        CALL(Place_ReturnToHandBy, effect, player, place);
    return 0;
}
