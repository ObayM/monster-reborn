#include "../types/duel.h"

/* a lasting mark names its card and stays after the card is gone */
GAME_FN(0x5709d0, CDECLCALL, uint32_t, Player_HasMark, (uint32_t player, uint32_t id)) {
    return (int32_t)CALL(Place_FindMark, player, PLACE_ITSELF, id) >= 0;
}
