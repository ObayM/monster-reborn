#include "../types/events.h"

/* The player gains life. */
GAME_FN(0x5787f0, CDECLCALL, void, Player_GainLife, (uint32_t player, uint32_t amount)) {
    if (amount == 0) return;
    if ((int32_t)amount > 0xffff) amount = 0xffff;

    CALL(Event_Post, EVENT_OF(player, EVENT_GAIN_LIFE), amount, 0, 1);
    CALL(Trigger_Post, Duel_Phase & 1, 0x11, ((player & 0xffff) << 16) | (amount & 0xffff));
    CALL(Field_CountRapidFireMagician, player);
}
