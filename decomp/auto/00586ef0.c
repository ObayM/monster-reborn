#include "../cards.h"

/* ties the target to this card */
GAME_FN(0x586ef0, CDECLCALL, uint16_t, Run_HoldTarget, (Effect *effect))
{
    uint32_t target = (uint32_t)effect;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;

    uint32_t at = effect->from, player = at & 1, place = at >> 1 & 0x1f;
    if (!ID(PLACE(player, place))) return 0;
    if (ID(PLACE(target & 1, target >> 8 & 0xff)))
        CALL(Event_AddLink, player, place << 8 | player, target, 2);
    return 0;
}
