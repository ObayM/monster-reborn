#include "../types/events.h"

GAME_FN(0x578430, CDECLCALL, uint32_t, Event_ShowFlip, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card, 1, 0);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_FLIP), kind, 1, 0);
}
