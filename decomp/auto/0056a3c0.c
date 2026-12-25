#include "../types/duel.h"

GAME_FN(0x56a3c0, CDECLCALL, uint32_t, Place_IsEmpty, (uint32_t player, int32_t place)) {
    return PLACE_OF(player, place)->card.id == 0;
}
