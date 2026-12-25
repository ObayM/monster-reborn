#include "../types/duel.h"

/* Switches every monster of the other player to the other position */
GAME_FN(0x58c890, CDECLCALL, uint16_t, Run_WindstormOfEtaqua, (Effect *effect))
{
    if (effect->negated) return 0;
    uint32_t spared = CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR);
    for (uint32_t place = 0; place < 5; place++) {
        uint32_t other = 1 - effect->player;
        Place *there = PLACE_OF(other, place);
        if (!there->card.id || !there->face_up) continue;
        if (spared && there->defense && (uint16_t)CALL(Monster_Race, other, place) == 1) continue;
        CALL(Effect_SwitchPosition, effect, 1 - effect->player, place, 0, 0);
    }
    return 0;
}
