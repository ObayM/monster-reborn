#include "../types/duel.h"

/* Targets any face-up spell or field card except the one this effect itself sits on */
GAME_FN(0x57c060, CDECLCALL, uint32_t, Target_MaskOfDispel, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if ((int32_t)place < 5 || (int32_t)place > 10) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, spot->card.id) == TYPE_TRAP) {
        return 0;
    }
    if (player != effect->player || place != effect->place) {
        return 1;
    }
    return 0;
}
