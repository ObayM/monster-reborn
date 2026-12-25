#include "../types/events.h"

/* Relinquished's effect: absorb the targeted monster, or send it to the graveyard when there is no room */

GAME_FN(0x586fb0, CDECLCALL, uint16_t, Run_Relinquished, (Effect *effect))
{
    /* the out slot starts out holding the effect pointer itself, as the original does */
    uint32_t target = (uint32_t)(uintptr_t)effect;

    if (effect->negated)
        return 0;

    uint16_t from = effect->from;
    CALL(Event_Post, ((uint32_t)from << 15) | EVENT_SET_EFFECT_READY, (from >> 1) & 0x1f, 0, 0);

    if (CALL(Effect_TargetIsThere, effect, 0, &target) == 0)
        return 0;

    int32_t zone = CALL(Field_FindFreeSpellZone, effect->player);

    from = effect->from;
    Place *holder = PLACE_OF(from & 1, (from >> 1) & 0x1f);
    if (holder->card.id != 0 && holder->face_up && zone >= 0) {
        CALL(Place_SendBy, effect, target & 0xff, (target >> 8) & 0xff, 1 - (target & 0xff), (uint32_t)zone);

        from = effect->from;
        uint32_t link_place = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | (from & 1);
        CALL(Place_LinkCard, from & 1, ((uint32_t)zone & 0xff) << 8 | link_place,
             ((from >> 1) & 0x1f) << 8 | link_place, LINK_ABSORBED);
    } else {
        CALL(Place_SendToGraveBy, effect, target & 0xff, (target >> 8) & 0xff);
    }
    return 0;
}
