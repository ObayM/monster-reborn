#include "../types/duel.h"

GAME_FN(0x5709f0, CDECLCALL, uint32_t, Player_FindMark, (uint32_t player, uint32_t id)) {
    return CALL(Place_FindMark, player, PLACE_ITSELF, id);
}
