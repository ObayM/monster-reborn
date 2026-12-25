#include "../types/duel.h"

/* a face-down monster */
GAME_FN(0x57b5a0, CDECLCALL, uint32_t, Target_NoblemanOfCrossout, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;

    if (place >= 5) return 0;

    Place *slot = PLACE_OF(spot & 1, place);
    if (slot->card.id == 0) return 0;

    return (uint32_t)(!slot->face_up);
}
