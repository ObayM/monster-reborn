#include "../types/duel.h"

/* destroys the effect's first target when a face-up trap lies there */
GAME_FN(0x5885a0, CDECLCALL, uint16_t, Run_RemoveTrap, (Effect *effect)) {
    if (effect->negated) {
        return 0;
    }

    Effect *effect_card = effect;
    uint32_t *out = (uint32_t *)&effect;   /* the looked-up value lands in the argument slot */
    int32_t found = (int32_t)CALL(Effect_TargetIsThere, effect_card, 0, out);
    if (found == 0) {
        return 0;
    }

    uint32_t target = *out;
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0) {
        return 0;
    }
    if ((CALL(Card_Type, spot->card.id) & 0xffff) != TYPE_TRAP) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }

    CALL(Place_DestroyBy, effect_card, player, place);
    return 0;
}
