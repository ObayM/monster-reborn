#include "../types/duel.h"

/* Limiter Removal targets a face up insect */
GAME_FN(0x57ba90, CDECLCALL, uint32_t, Target_LimiterRemoval, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (PLACE_OF(player, place)->card.id == 0 || effect->player != player || place >= 5 || !PLACE_OF(player, place)->face_up)
        return 0;
    return (uint16_t)CALL(Monster_Race, player, place) == 7;
}
