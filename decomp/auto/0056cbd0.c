#include "../types/duel.h"

/* how many copies of a card lie in a player's graveyard */
GAME_FN(0x56cbd0, CDECLCALL, int32_t, Grave_CountKind, (uint32_t player, int32_t id)) {
    Player *self = PLAYER_OF(player);
    int32_t count = 0;
    for (int32_t i = 0; i < (int32_t)self->grave_count; i++) {
        if ((uint16_t)CALL(Card_Kind, self->grave[i].id) == (uint16_t)id)
            count++;
    }
    return count;
}
