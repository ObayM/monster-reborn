#include "../types/place_marks.h"

/* Returns the mark whose spot has the asked-for player, card and place, or 0. */
GAME_FN(0x487930, THISCALL, uint32_t, PlaceMarks_Find, (PlaceMarks *self, uint32_t player, uint32_t card, uint32_t place)) {
    for (SharedRef *entry = (SharedRef *)self->marks.first; entry != (SharedRef *)self->marks.last; entry++) {
        void *mark = entry->obj;
        uint32_t spot = VCALL(mark, PLACEMARK_GET_SPOT);
        uint32_t id = *(uint16_t *)spot;

        if (player == (id & 1)) {
            uint32_t tag = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            if (place + card == tag) {
                return (uint32_t)mark;
            }
        }
    }
    return 0;
}
