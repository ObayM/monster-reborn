#include "../types/events.h"

GAME_FN(0x5784a0, CDECLCALL, uint32_t, Player_LoseLife, (uint32_t player, int32_t amount)) {
    if (amount == 0) return 0;
    if (amount > 0xffff) amount = 0xffff;
    return CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), amount, 0, 1);
}
