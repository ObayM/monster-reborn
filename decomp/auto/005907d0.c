#include "../types/duel.h"

GAME_FN(0x5907d0, CDECLCALL, uint16_t, Run_SwitchPosition, (Effect *effect))
{
    if (effect->negated)
        return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
        return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0)
        return 0;
    if (!spot->face_up)
        return 0;
    CALL(Place_ChangeFlag, player, place, PLACE_FLAG_POSITION_LOCKED, 1);
    CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
    return 0;
}
