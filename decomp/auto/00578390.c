#include "../types/events.h"

GAME_FN(0x578390, CDECLCALL, uint32_t, Event_ShowEffect, (uint32_t player, uint32_t card, uint32_t place)) {
    uint32_t kind = CALL(Card_Kind, card);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EFFECT), kind, place, 0);
}
