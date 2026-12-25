#include "../types/duel.h"

GAME_FN(0x5990a0, CDECLCALL, uint32_t, Ritual_TableLevels, (uint32_t player)) {
    uint32_t sum = 0;

    for (uint32_t owner = 0; owner < 2; owner++) {
        for (int32_t place_index = 0; place_index < 5; place_index++) {
            if (CALL(Place_CanTribute, player, owner, (uint32_t)place_index) != 0) {
                Place *place = PLACE_OF(owner, place_index);
                if (player == owner || place->face_up) {
                    sum += CALL(Card_Level, place->card.id) & 0xffff;
                }
            }
        }
    }
    return sum;
}
