#include "../types/duel.h"

GAME_FN(0x56a8e0, CDECLCALL, int32_t, Grave_CountType, (uint32_t player, int32_t type)) {
    Player *self = PLAYER_OF(player);
    if (self->grave_count == 0)
        return 0;
    int32_t count = 0;
    uint32_t i = 0;
    do {
        uint16_t grave_type = (uint16_t)CALL(Card_Type, self->grave[i].id);
        if (grave_type == (uint16_t)type)
            count++;
        i++;
    } while (i < self->grave_count);
    return count;
}
