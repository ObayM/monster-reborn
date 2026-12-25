#include "../types/duel.h"

GAME_FN(0x569d50, CDECLCALL, uint32_t, Field_CountMonsters, (uint32_t side)) {
    uint32_t count = 0;
    for (uint32_t place = 0; place < 5; place++) {
        if (PLACE_OF(side, place)->card.id != 0) count++;
    }
    return count & 0xffff;
}
