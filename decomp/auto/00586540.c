#include "../types/duel.h"

/* everything the card's own target check accepts */
GAME_FN(0x586540, CDECLCALL, uint32_t, Run_DestroyAllOfKind, (Effect *effect)) {
    uint32_t mask = 0;

    if (effect->negated) {
        return (uint32_t)effect & 0xffff0000u;
    }
    /* one bit per monster zone, the second player's in the top half */
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t zone = 0; zone < 5; zone++) {
            if (CALL(Target_KindToDestroy, effect, TABLE_SPOT(player, zone)) != 0) {
                mask |= 1u << (player * 16 + zone);
            }
        }
    }
    return CALL(Field_DestroyBy, effect, mask) & 0xffff0000u;
}
