#include "../types/duel.h"

/* fills the effect with the card lying in a place, then asks if it can be used from there.
 * The index, part and cost flag naming its place on the chain are kept, by_other is set anew */
GAME_FN(0x57e160, CDECLCALL, uint32_t, Effect_CanUseAt, (Effect *effect, uint32_t user, uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);
    uint16_t chain = effect->from;      /* bits 6 to 13 and the cost flag stay */

    effect->id = spot->card.id;
    effect->from = (uint16_t)((chain & 0xbfc0) | (player & 1) | (place & 0x1f) << 1 | (user != player) << 14);
    effect->serial = Card_Serial(spot->card.word);
    if (spot->face_up)
        return CALL(Effect_CanUseFaceUp, effect, 0);
    return CALL(Effect_CanUseSet, effect, 0);
}
