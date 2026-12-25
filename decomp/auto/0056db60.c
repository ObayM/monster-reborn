#include "../types/duel.h"

/* Finds the first mark on a place that names a card with the given tag in its link source */
GAME_FN(0x56db60, CDECLCALL, int32_t, Place_FindMarkTag, (uint32_t side, int32_t slot, uint32_t tag)) {
    Place *place = PLACE_OF(side, slot);
    uint32_t count = place->link_count;
    for (uint32_t i = 0; i < count; i++) {
        uint8_t kind = place->links[i].type;
        if (kind == LINK_MARK || (kind >= LINK_LASTING_MARK && kind <= LINK_CONTROL_MARK)) {
            if ((uint16_t)(place->link_from[i] & 0xe000) == (uint16_t)tag)
                return i;
        }
    }
    return -1;
}
