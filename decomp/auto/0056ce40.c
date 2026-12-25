#include "../types/duel.h"

/* Counts the monsters among a player's banished cards; ones marked 0x80 in banished_how count only when asked for. */
GAME_FN(0x56ce40, CDECLCALL, uint32_t, Banished_CountMonsters, (uint32_t player, uint32_t include_marked)) {
    Player *self = PLAYER_OF(player);
    uint32_t monsters = 0;
    for (uint32_t i = 0; i < self->banished_count; i++) {
        if ((uint8_t)self->banished_how[i] == 0x80) {
            if (include_marked)
                monsters++;
        } else {
            uint32_t type = CALL(Card_Type, self->banished[i].id);
            if ((uint16_t)type < TYPE_TRAP)
                monsters++;
        }
    }
    return monsters;
}
