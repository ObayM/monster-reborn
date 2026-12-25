#include "../types/duel.h"

/* whether the target is a face up dragon */
GAME_FN(0x57a790, CDECLCALL, uint32_t, Target_FaceUpDragon, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t race = CALL(Monster_Race, player, place);
    Place *spot;

    (void)effect;
    if (place >= 5) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    return (uint16_t)race == 1;
}
