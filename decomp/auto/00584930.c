#include "../cards.h"

/* Stop Defense: turns the target monster back into attack position */
GAME_FN(0x584930, CDECLCALL, uint16_t, Run_StopDefense, (Effect *effect))
{
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;
    uint32_t player = target & 0xff, place = target >> 8 & 0xff;
    if (!CALL(Effect_GetsPastBigShieldGardna, effect, player, place)) return 0;
    uint16_t flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + (player & 1) * 0xd44 + place * 0x90);
    if (flags & 1) CALL(Effect_SwitchPosition, effect, player, place, !(flags & 2), 1);
    return 0;
}
