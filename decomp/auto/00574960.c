#include "../types/events.h"

/* Posts EVENT_SET_LINK for a place; the 0x8000 player bit of the event comes from the first argument. */
GAME_FN(0x574960, CDECLCALL, uint32_t, Event_PostFlag, (uint32_t player, uint32_t place, uint32_t link_index)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), ((link_index & 0xff) << 8) | (place & 0xff), 0, 0);
}
