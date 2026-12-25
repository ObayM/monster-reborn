#include "../types/duel.h"

/* how many marks on a place name a card of the given kind */
GAME_FN(0x56daa0, CDECLCALL, int32_t, Place_CountMarks, (uint32_t side, int32_t slot, int16_t kind))
{
    Place *place = PLACE_OF(side, slot);
    int32_t count = 0;
    for (int32_t i = 0; i < (int32_t)place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_MARK || type == LINK_LASTING_MARK || type == LINK_STATS_MARK || type == LINK_CONTROL_MARK) {
            if ((int16_t)CALL(Card_Kind, place->link_from[i]) == kind)
                count++;
        }
    }
    return count;
}
