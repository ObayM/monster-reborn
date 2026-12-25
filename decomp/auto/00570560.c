#include "../types/duel.h"

/* how many cards lie in one of a player's piles; for a table spot, whether one lies there */
GAME_FN(0x570560, CDECLCALL, uint32_t, Place_CountCards, (uint32_t player, int32_t place)) {
    switch (place) {
    case PLACE_HAND:     return PLAYER_OF(player)->hand_count;
    case PLACE_FUSION:   return PLAYER_OF(player)->fusion_count;
    case PLACE_DECK:     return PLAYER_OF(player)->deck_count;
    case PLACE_GRAVE:    return PLAYER_OF(player)->grave_count;
    case PLACE_BANISHED: return PLAYER_OF(player)->banished_count;
    }
    return PLACE_OF(player, place)->card.id != 0;
}
