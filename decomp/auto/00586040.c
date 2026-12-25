#include "../types/duel.h"

/* Tiger Dragon: destroys its targets, unless it was negated */
GAME_FN(0x586040, CDECLCALL, uint16_t, Run_TigerDragon, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t mask = 0;

    for (int32_t index = 0; index < effect->target_count; index++) {
        uint32_t spot;
        if (!CALL(Effect_TargetIsThere, effect, index, &spot))
            continue;

        uint32_t player = spot & 0xff;
        uint32_t place = (spot >> 8) & 0xff;

        if (CALL(Effect_IsTarget, effect, player, place))
            mask |= 1u << (((player << 4) + place) & 31);
    }

    CALL(Field_DestroyBy, effect, mask);
    return 0;
}
