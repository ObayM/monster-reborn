#include "../types/duel.h"

/* stores one link of a place: where the card behind it lies and what the link is.
 * The first argument packs the player and the place (TABLE_SPOT) */
GAME_FN(0x56b1c0, CDECLCALL, void, Place_SetLink, (uint32_t spot, uint32_t index, uint32_t from, uint32_t kind)) {
    Place *here = PLACE_OF(spot & 1, (spot >> 8) & 0xff);
    here->link_from[index] = (uint16_t)from;
    *(uint16_t *)&here->links[index] = (uint16_t)kind;
}
