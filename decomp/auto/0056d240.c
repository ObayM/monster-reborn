#include "../types/duel.h"

GAME_FN(0x56d240, CDECLCALL, int32_t, Hand_FindSpell, (uint32_t player)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return -1;
    for (int32_t i = 0; ; i++) {
        uint32_t kind = self->hand[i].id;
        if (kind != 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL)
            return i;
        if (i + 1 >= (int32_t)self->hand_count)
            break;
    }
    return -1;
}
