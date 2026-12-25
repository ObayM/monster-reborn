#include "../types/duel.h"

/* Targets a face-down defense monster on the other player's side */
GAME_FN(0x582790, CDECLCALL, uint32_t, CanUse_ShadowOfEyes, (Effect *effect, uint32_t unused, uint32_t flag)) {
    if (flag)
        return 0;
    if (effect->index != 7 && effect->index != 8)
        return 0;

    uint32_t target = effect->value;
    uint32_t side = (target >> 8) & 1;
    uint32_t place = (target >> 9) & 0xf;
    if (!(target & 0x2000))
        return 0;
    if (target & 0x4000)
        return 0;
    if (side == effect->player)
        return 0;

    Place *spot = PLACE_OF(side, place);
    if (!spot->card.id)
        return 0;
    if (!spot->defense)
        return 0;
    if (spot->face_up)
        return 0;
    return CALL(Place_CanBeTargeted, side, place) != 0 ? 2 : 0;
}
