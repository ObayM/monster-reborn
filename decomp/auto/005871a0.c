#include "../cards.h"

/* Barrel Dragon: three coin tosses, with two or more heads its target is destroyed */
GAME_FN(0x5871a0, CDECLCALL, uint16_t, Run_BarrelDragon, (Effect *effect))
{
    uint32_t target, heads = 0;
    int tails = 0;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    for (int i = 0; i < 3; i++) {
        if (CALL(Rand_Range, 2)) heads |= 1u << i;
        else tails++;
    }
    uint32_t at = effect->from;
    CALL(Event_Post, (uint16_t)(at << 15) | 0xe1, 0, heads, at >> 1 & 0x1f);
    if (tails > 1) CALL(Place_DestroyBy, effect, target & 0xff, target >> 8 & 0xff);

    at = effect->from;
    uint32_t slot = at >> 1 & 0x1f;
    if (PLACE_OF(at & 1, slot)->card.id)
        CALL(Event_Post, (uint16_t)(at << 15) | 0x94, slot, 0, 0);
    return 0;
}
