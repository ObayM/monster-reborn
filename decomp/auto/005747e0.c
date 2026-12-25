#include "../types/events.h"

GAME_FN(0x5747e0, CDECLCALL, uint32_t, Event_AddLink, (uint32_t player, uint32_t from, uint32_t place, uint32_t link)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_ADD_LINK), from, place, link);
}
