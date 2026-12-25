#include "../types/battle.h"

/* the id of the card Card_At() would find */
GAME_FN(0x570230, CDECLCALL, uint32_t, Card_IdAt, (uint32_t player, uint32_t zone, int32_t idx)) {
    Player *self = PLAYER_OF(player);
    switch (zone) {
    case PLACE_HAND:
        return self->hand[(uint32_t)idx].id;
    case PLACE_FUSION:
        return self->fusion[(uint32_t)idx].id;
    case PLACE_DECK:
        return self->deck[(uint32_t)idx].id;
    case PLACE_GRAVE:
        return self->grave[(uint32_t)idx].id;
    case PLACE_BANISHED:
        return self->banished[(uint32_t)idx].id;
    }

    int32_t place = (int32_t)(zone + (uint32_t)idx);
    if (place < PLACE_HAND)
        return PLACE_OF(player, (uint32_t)place)->card.id;

    if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
        return BATTLE.attacker_copy.card.id;
    return BATTLE.target_copy.card.id;
}
