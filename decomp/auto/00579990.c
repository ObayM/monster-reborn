#include "../types/events.h"

GAME_FN(0x579990, CDECLCALL, void, Place_ChangeFlag, (uint32_t player, int32_t place, uint32_t flag, int32_t on)) {
    Place *target = PLACE_OF(player, place);
    if ((int32_t)((target->state >> (flag & 31)) & 1) != on) {
        CALL(Place_SetFlag, player, place, flag, on);
        CALL(Event_Post, EVENT_OF(player, EVENT_SET_PLACE_FLAG), place, flag, on);
    }
}
