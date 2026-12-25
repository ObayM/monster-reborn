#include "../types/battle.h"

/* the card word in a hand slot, one of the piles, on the table, or in the current fight */
GAME_FN(0x5700f0, CDECLCALL, uint32_t, Card_At, (uint32_t player, uint32_t zone, int32_t idx)) {
    switch (zone) {
    case PLACE_HAND:
        return (uint32_t)&PLAYER_OF(player)->hand[(uint32_t)idx];
    case PLACE_FUSION:
        return (uint32_t)&PLAYER_OF(player)->fusion[(uint32_t)idx];
    case PLACE_DECK:
        return (uint32_t)&PLAYER_OF(player)->deck[(uint32_t)idx];
    case PLACE_GRAVE:
        return (uint32_t)&PLAYER_OF(player)->grave[(uint32_t)idx];
    case PLACE_BANISHED:
        return (uint32_t)&PLAYER_OF(player)->banished[(uint32_t)idx];
    }

    int32_t place = (int32_t)(zone + (uint32_t)idx);
    if (place <= PLACE_FIELD)
        return (uint32_t)&PLACE_OF(player, (uint32_t)place)->card;

    if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
        return (uint32_t)&BATTLE.attacker_copy.card;
    return (uint32_t)&BATTLE.target_copy.card;
}
