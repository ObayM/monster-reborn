#include "../types/duel.h"

/* a mark is an effect that stays after its card is gone; find the one on a place naming the given kind */
GAME_FN(0x56da10, CDECLCALL, int32_t, Place_FindMark, (uint32_t side, int32_t idx, int32_t kind))
{
    Place *place = PLACE_OF(side, idx);
    for (int32_t i = 0; i < (int32_t)place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_MARK || type == LINK_LASTING_MARK || type == LINK_STATS_MARK || type == LINK_CONTROL_MARK) {
            /* a mark names its card instead of where it lies */
            if ((uint16_t)CALL(Card_Kind, place->link_from[i]) == (uint16_t)kind)
                return i;
        }
    }
    return -1;
}
