#include "../types/duel.h"

/* Shadow of Eyes: turns the monster it targets face up in attack position */
GAME_FN(0x58da00, CDECLCALL, uint32_t, Run_ShadowOfEyes, (Effect *effect)) {
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, 0))
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t spot = (target >> 8) & 0xff;
    Place *place = PLACE_OF(player, spot);

    if (!place->defense || place->face_up)
        return 0;

    return CALL(Effect_SwitchPosition, effect, player, spot, 1, 0) & 0xffff0000u;
}
