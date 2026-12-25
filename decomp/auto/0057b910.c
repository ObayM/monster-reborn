#include "../types/duel.h"

/* Dark Jeroid: a face-up monster of the other player */
GAME_FN(0x57b910, CDECLCALL, uint32_t, Target_DarkJeroid, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (target->card.id == 0)
        return 0;
    if (player == effect->player)
        return 0;
    if (!target->face_up)
        return 0;

    return (uint16_t)CALL(Monster_Race, player, place) == 7;
}
