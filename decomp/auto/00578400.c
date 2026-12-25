#include "../types/events.h"

GAME_FN(0x578400, CDECLCALL, uint32_t, Event_ShowCard, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_CARD), kind, 1, 0);
}
