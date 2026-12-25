#include "../types/duel.h"

/* Darkness Approaches: turn the target monster face down, unless Light of Intervention stops it */
GAME_FN(0x589b70, CDECLCALL, uint16_t, Run_DarknessApproaches, (Effect *effect)) {
    uint32_t slot;

    if (effect->negated)
        return 0;
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0)
        return 0;

    slot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &slot) == 0)
        return 0;

    uint32_t spot = slot;
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0)
        CALL(Place_TurnOverBy, effect, player, place, 0);
    return 0;
}
