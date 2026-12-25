#include "../types/events.h"

/* the cost of an effect: the last argument of EVENT_LOSE_LIFE stays 0, so it isn't battle damage */
GAME_FN(0x578460, CDECLCALL, void, Player_PayLife, (uint32_t player, int32_t amount)) {
    if (amount == 0) return;
    uint32_t paid = (uint32_t)amount;
    if (amount > 0xffff) paid = 0xffff;
    CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), paid, 0, 0);
}
