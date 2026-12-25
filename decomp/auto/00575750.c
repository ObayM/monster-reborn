#include "../types/events.h"

GAME_FN(0x575750, CDECLCALL, void, Place_MoveTo, (uint32_t unused, uint32_t from, uint32_t to)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    uint32_t to_player = to & 0xff;
    uint32_t to_place = (to >> 8) & 0xff;

    if (PLACE_OF(from_player, from_place)->card.id == 0) return;
    if (PLACE_OF(to_player, to_place)->card.id != 0) return;
    CALL(Event_Post, EVENT_OF(from_player, EVENT_MOVE_TO_PLACE), from, to, 0);
    CALL(Monster_ControlChanged, from, to);
}
