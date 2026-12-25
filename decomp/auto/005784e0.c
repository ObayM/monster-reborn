#include "../types/events.h"

GAME_FN(0x5784e0, CDECLCALL, void, Player_TakeDamage, (uint32_t player, int32_t amount)) {
    if (amount == 0) return;
    if (amount > 0xffff) amount = 0xffff;
    CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), (uint32_t)amount, 0, 1);
    CALL(Trigger_Post, Duel_Phase & 1, 0x10, (player & 0xffff) << 16 | (amount & 0xffff));
}
