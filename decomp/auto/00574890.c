#include "../types/events.h"

/* Removes from the card at (side, place) the link that points back to the spot `from`, if it has one. */
GAME_FN(0x574890, CDECLCALL, void, Place_DropLink, (uint32_t side, uint32_t place, uint32_t from, uint32_t only_one)) {
    int32_t link = (int32_t)CALL(Place_FindLink, side, place, from & 0xff, (from >> 8) & 0xff);
    if (link >= 0) {
        uint32_t number = ((side != 0) ? 0x8000u : 0u) | EVENT_REMOVE_LINKS;
        uint32_t spot = ((place & 0xffu) << 8) | (side & 0xffu);
        uint32_t how = ((only_one == 0 ? 1u : 0u) << 8) | LINK_EQUIP;
        CALL(Event_Post, number, from, spot, how);
    }
}
