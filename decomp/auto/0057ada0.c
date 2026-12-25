#include "../types/duel.h"

GAME_FN(0x57ada0, CDECLCALL, uint32_t, Target_WidespreadRuin, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    return !spot->defense;
}
