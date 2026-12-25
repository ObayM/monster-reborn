#include "../types/duel.h"

GAME_FN(0x56a5c0, CDECLCALL, uint32_t, Place_Clear, (uint32_t player, int32_t place)) {
    return CALL(MemZero, &PLACE_OF(player, place)->card, sizeof(Place));
}
