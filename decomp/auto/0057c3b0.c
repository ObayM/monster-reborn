#include "../types/duel.h"

/* Targets a face-up fusion monster */
GAME_FN(0x57c3b0, CDECLCALL, uint32_t, Target_DeFusion, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t kind;

    (void)effect;

    if ((int32_t)place >= 5) {
        return 0;
    }
    kind = spot->card.id;
    if (kind == 0) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, kind) >= TYPE_TRAP) {
        return 0;
    }
    return (uint16_t)CALL(Card_Frame, kind) == 2;   /* 2: fusion monster */
}
