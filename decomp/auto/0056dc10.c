#include "../types/duel.h"

/* finds on a card the link to the card lying at the given place */
GAME_FN(0x56dc10, CDECLCALL, int32_t, Place_FindLink,
        (uint32_t side, uint32_t idx, uint32_t target_player, uint32_t target_place))
{
    Place *place = PLACE_OF(side, idx);
    if (place->card.id == 0)
        return -1;

    for (uint32_t i = 0; i < place->link_count; i++) {
        uint32_t type = place->links[i].type;
        if (type == LINK_EQUIP || type == LINK_TARGET || (type >= 4 && type <= 8)) {
            uint32_t spot = place->link_from[i];
            if ((spot & 0xff) == target_player && (spot >> 8) == target_place)
                return (int32_t)i;
        }
    }
    return -1;
}
