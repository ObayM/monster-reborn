#include "../types/duel.h"

GAME_FN(0x56a600, CDECLCALL, uint32_t, Place_MoveToBanished, (uint32_t player, uint32_t place)) {
    CALL(Banished_AddCard, &PLACE_OF(player, place)->card.word, 0);
    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}
