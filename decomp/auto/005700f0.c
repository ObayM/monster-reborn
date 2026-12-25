#include "../types/battle.h"

/* the card word in a hand slot, one of the piles, on the table, or in the current fight */
GAME_FN(0x5700f0, CDECLCALL, uint32_t, Card_At, (uint32_t player, uint32_t zone, int32_t idx)) {
    Card *card;
    switch (zone) {
    case PLACE_HAND:
        card = PLAYER_OF(player)->hand + idx;
        break;
    case PLACE_FUSION:
        card = PLAYER_OF(player)->fusion + idx;
        break;
    case PLACE_DECK:
        card = PLAYER_OF(player)->deck + idx;
        break;
    case PLACE_GRAVE:
        card = PLAYER_OF(player)->grave + idx;
        break;
    case PLACE_BANISHED:
        card = PLAYER_OF(player)->banished + idx;
        break;
    default: {
        int32_t place = zone + idx;
        if (place <= PLACE_FIELD)
            card = &PLACE_OF(player, place)->card;
        else if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
            card = &BATTLE.attacker_copy.card;
        else
            card = &BATTLE.target_copy.card;
        break;
    }
    }
    return (uint32_t)card;
}
