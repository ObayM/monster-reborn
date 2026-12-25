#include "../types/duel.h"

/* finds the hand card whose card kind is the given one, -1 if there is none */
GAME_FN(0x56d340, CDECLCALL, int32_t, Hand_FindKind, (uint32_t player, uint32_t kind))
{
    Player *self = PLAYER_OF(player);
    for (uint32_t i = 0; i < self->hand_count; i++) {
        if ((uint16_t)CALL(Card_Kind, self->hand[i].id) == (uint16_t)kind)
            return i;
    }
    return -1;
}
