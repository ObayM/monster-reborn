#include "../types/duel.h"

/* Removes from every monster on the table the link that points to the card at (player, place). */
GAME_FN(0x574b50, CDECLCALL, void, Field_DropLinksTo, (uint8_t player, uint8_t place)) {
    uint32_t from = TABLE_SPOT(player, place);
    for (uint32_t side = 0; side < 2; side++)
        for (uint32_t monster = 0; monster < 5; monster++)
            CALL(Place_DropLink, side, monster, from, 1);
}
