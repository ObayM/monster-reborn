#include "../types/duel.h"

/* Dragon Capture Jar: turns every face-up dragon on the field into defense position */
GAME_FN(0x5849d0, CDECLCALL, uint16_t, Run_DragonCaptureJar, (Effect *effect)) {
    if (effect->negated || PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < 5; place++) {
            Place *there = PLACE_OF(player, place);
            if (!there->defense && there->face_up && there->card.id
                && (uint16_t)CALL(Monster_Race, player, place) == 1)
                CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
        }
    return 0;
}
