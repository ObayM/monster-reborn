#include "../types/duel.h"

GAME_FN(0x57a930, CDECLCALL, uint32_t, Target_Monster, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
