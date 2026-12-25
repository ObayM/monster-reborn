#include "../types/duel.h"

/* drops one of the effects on a card and closes the gap behind it */
GAME_FN(0x5695e0, CDECLCALL, void, Place_RemoveLink, (uint32_t player, uint32_t place, int32_t index)) {
    Place *spot = PLACE_OF(player, place);
    uint16_t count = spot->link_count;
    if (index < (int32_t)(uint32_t)count) {
        count--;
        spot->link_count = count;
        for (int32_t i = index; i < (int32_t)(uint32_t)spot->link_count; i++) {
            spot->link_from[i] = spot->link_from[i + 1];
            spot->links[i] = spot->links[i + 1];
        }
    }
}
