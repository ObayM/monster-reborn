#include "../types/duel.h"

/* Removes every link on the table whose card lies at the given place. */
GAME_FN(0x56a490, CDECLCALL, uint32_t, Place_DropLinks, (uint32_t player, uint32_t place)) {
    uint16_t match = (uint16_t)((player & 0xff) | ((place & 0xff) << 8));

    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t spot = 0; spot < 12; spot++) {
            Place *here = PLACE_OF(side, spot);
            for (int i = 0; i < here->link_count; i++) {
                uint8_t type = here->links[i].type;
                if (type >= LINK_EQUIP && type <= LINK_FIELD && type != LINK_MARK && here->link_from[i] == match) {
                    CALL(Place_RemoveLink, side, spot, i);
                    i--;
                }
            }
        }
    }
    return 2;
}
