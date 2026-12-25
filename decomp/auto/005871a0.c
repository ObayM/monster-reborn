#include "../types/events.h"

/* Barrel Dragon: three coin tosses, with two or more heads its target is destroyed */
GAME_FN(0x5871a0, CDECLCALL, uint16_t, Run_BarrelDragon, (Effect *effect)) {
    uint32_t target;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    uint32_t heads = 0;
    int tails = 0;
    for (int toss = 0; toss < 3; toss++) {
        if (CALL(Rand_Range, 2)) heads |= 1u << toss;
        else tails++;
    }

    uint32_t from = effect->from;
    CALL(Event_Post, EVENT_OF(from & 1, EVENT_TOSS_COINS), 0, heads, from >> 1 & 0x1f);

    if (tails > 1) CALL(Place_DestroyBy, effect, target & 0xff, target >> 8 & 0xff);

    from = effect->from;
    uint32_t place = from >> 1 & 0x1f;
    if (PLACE_OF(from & 1, place)->card.id)
        CALL(Event_Post, EVENT_OF(from & 1, EVENT_SET_EFFECT_READY), place, 0, 0);
    return 0;
}
