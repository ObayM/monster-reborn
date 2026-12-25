#include "../types/duel.h"

/* Removes the links of a place to another one; with all zero, only the first */
GAME_FN(0x56abe0, CDECLCALL, void, Place_RemoveLinksFrom, (uint32_t spot, uint32_t from, uint32_t all)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *self = PLACE_OF(player, place);

    if (self->link_count == 0) return;
    for (int32_t i = 0; i < (int32_t)self->link_count; ) {
        uint8_t type = self->links[i].type;
        if (type >= LINK_EQUIP && type <= LINK_FIELD && type != LINK_MARK &&
            self->link_from[i] == (uint16_t)from) {
            CALL(Place_RemoveLink, player, place, (uint32_t)i);
            if (all == 0) return;
            continue;   /* the list has shifted, look at the same index again */
        }
        i++;
    }
}
