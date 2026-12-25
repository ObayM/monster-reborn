#include "../types/duel.h"

/* Nobleman of Extermination: a face-down spell or trap that isn't the card that used the effect */
GAME_FN(0x57b600, CDECLCALL, uint32_t, Target_NoblemanOfExtermination, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if ((int32_t)place < PLACE_SPELL || (int32_t)place > PLACE_FIELD)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (target->card.id == 0)
        return 0;
    if (player == effect->player && place == effect->place)
        return 0;

    return !target->face_up;
}
