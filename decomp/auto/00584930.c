#include "../types/duel.h"

/* Stop Defense: turns the target monster back into attack position */
GAME_FN(0x584930, CDECLCALL, uint16_t, Run_StopDefense, (Effect *effect))
{
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;
    uint32_t player = target & 0xff, place = target >> 8 & 0xff;
    if (!CALL(Effect_GetsPastBigShieldGardna, effect, player, place)) return 0;
    Place *there = PLACE_OF(player, place);
    if (there->defense) CALL(Effect_SwitchPosition, effect, player, place, !there->face_up, 1);
    return 0;
}
