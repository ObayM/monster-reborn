#include "../types/duel.h"

/* Targets a face-down monster of the other player, only in defense position */
GAME_FN(0x57bf30, CDECLCALL, uint32_t, Target_FireFistBear, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;

    if (player != 1u - (FIELD(uint8_t, effect, 2) & 1u)) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }

    spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (spot->face_up) {
        return 0;
    }
    return spot->defense;
}
