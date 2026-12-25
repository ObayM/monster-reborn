#include "../types/duel.h"

GAME_FN(0x56a570, CDECLCALL, uint32_t, Place_MoveToGrave, (uint32_t player, int32_t place)) {
    CALL(Grave_AddCard, &PLACE_OF(player, place)->card.word);
    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}
