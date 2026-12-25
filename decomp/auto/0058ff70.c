#include "../types/duel.h"

/* Mask of Dispel: only goes off on the spell it lies on, and then ties itself to that spell's target */
GAME_FN(0x58ff70, CDECLCALL, uint16_t, Run_MaskOfDispel, (Effect *effect))
{
    uint16_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = from >> 1 & 0x1f;
    if (PLACE_OF(player, place)->card.id != effect->id)
        return 0;
    if (!CALL(Effect_TargetIsThere, effect, 0, 0))
        return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    if (!CALL(Target_MaskOfDispel, effect, target & 0xffff))
        return 0;
    from = effect->from;
    CALL(Event_AddLink, from & 1, TABLE_SPOT(from & 1, from >> 1 & 0x1f), target, LINK_TARGET);
    return 0;
}
