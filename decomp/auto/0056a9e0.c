#include "../types/duel.h"

/* the first place holding a face-down card of this kind that may be used, or -1 */
GAME_FN(0x56a9e0, CDECLCALL, int32_t, Field_FindSetReady, (uint32_t player, uint32_t kind)) {
    for (uint32_t place = 5; place <= 10; place++) {
        Place *spot = PLACE_OF(player, place);
        uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
        if (spot->card.id == id && !spot->face_up && !spot->negated && spot->may_use)
            return (int32_t)place;
    }
    return -1;
}
