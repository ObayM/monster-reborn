#include "../types/events.h"

/* turns a card up, or down again, without setting anything off */
GAME_FN(0x575160, CDECLCALL, uint32_t, Place_Reveal, (uint32_t player, uint32_t place, uint32_t how)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_TURN_OVER), place, how, 0x100);
}
