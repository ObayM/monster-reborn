#include "../types/duel.h"

GAME_FN(0x569c50, CDECLCALL, uint32_t, Field_CountKind, (uint32_t player, uint32_t kind)) {
    uint32_t count = 0;
    for (uint32_t place = 0; place < 11; place++) {
        uint32_t idx = PLACE_OF(player, place)->card.id;
        if ((uint16_t)CALL(Card_Kind, idx) == (uint16_t)kind) count++;
    }
    return count;
}
