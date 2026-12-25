#include "../types/duel.h"

GAME_FN(0x569bf0, CDECLCALL, uint32_t, Field_CountRace, (uint32_t player, uint32_t race)) {
    uint32_t count = 0;
    for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if (!spot->face_up) continue;
        if ((uint16_t)CALL(Monster_Race, player, place) == (uint16_t)race) count++;
    }
    return count;
}
