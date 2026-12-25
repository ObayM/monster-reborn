#include "../types/duel.h"

/* whether the target is a face up Relinquished or Thousand-Eyes Restrict that holds a monster */
GAME_FN(0x57a4b0, CDECLCALL, uint32_t, Target_FreeRelinquished, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;
    uint32_t kind;

    if (place > 4) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    kind = CALL(Card_Kind, spot->card.id) & 0xffff;
    if (kind != KIND_RELINQUISHED && kind != KIND_THOUSAND_EYES_RESTRICT) {
        return 0;
    }
    return (CALL(Place_FindAbsorbed, player, place) & 0xffff) == 0xffff;
}
