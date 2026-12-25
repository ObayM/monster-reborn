#include "../types/duel.h"

GAME_FN(0x5674b0, CDECLCALL, uint32_t, Place_ForgetHistory, (uint32_t player, int32_t place)) {
    return CALL(Card_ForgetHistory, &PLACE_OF(player, place)->card);
}
