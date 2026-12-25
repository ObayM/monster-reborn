#include "../types/duel.h"

GAME_FN(0x56d2c0, CDECLCALL, int32_t, Hand_CountKind, (uint32_t player, int32_t kind)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return 0;
    int32_t count = 0;
    for (uint32_t i = 0; ; i++) {
        if ((uint16_t)CALL(Card_Kind, self->hand[i].id) == (uint16_t)kind)
            count++;
        if (i + 1 >= self->hand_count)
            break;
    }
    return count;
}
