#include "../types/duel.h"

/* ties the target to this card */
GAME_FN(0x586ef0, CDECLCALL, uint16_t, Run_HoldTarget, (Effect *effect)) {
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    uint32_t player = effect->player, place = effect->place;
    if (!PLACE_OF(player, place)->card.id) return 0;
    if (PLACE_OF(target & 1, (target >> 8) & 0xff)->card.id)
        CALL(Event_AddLink, player, place << 8 | player, target, LINK_TARGET);
    return 0;
}
