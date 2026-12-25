#include "../types/duel.h"

/* Fairy's Hand Mirror: give the spell it answers the monster that was picked as the new target */
GAME_FN(0x589c00, CDECLCALL, uint16_t, Run_FairysHandMirror, (Effect *effect, Effect *cause)) {
    Effect *mirror = effect;
    uint32_t spot;

    if (mirror->negated)
        return 0;
    /* Effect_TargetIsThere puts the place of target 0 over the first argument on the stack */
    if (CALL(Effect_TargetIsThere, mirror, 0, &effect) == 0)
        return 0;
    spot = (uint32_t)effect;
    if (PLACE_OF(spot & 1, (spot >> 8) & 0xff)->card.id == 0)
        return 0;
    cause->targets[0] = mirror->targets[0];
    return 0;
}
