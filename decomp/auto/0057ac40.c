#include "../types/duel.h"

/* only cards in the spell and field zones qualify */
GAME_FN(0x57ac40, CDECLCALL, uint32_t, Target_TigerDragon, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place < PLACE_SPELL || place > PLACE_FIELD) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    return !spot->face_up;
}
