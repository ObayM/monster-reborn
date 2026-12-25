#include "../types/duel.h"

/* Destroys the monster a card like Relinquished holds absorbed, wherever it lies */
GAME_FN(0x574eb0, CDECLCALL, void, Monster_DestroyAbsorbed, (uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);

    for (uint32_t i = 0; i < spot->link_count; i++) {
        if (spot->links[i].type == LINK_ABSORBED) {
            uint16_t from = spot->link_from[i];
            CALL(Place_Destroy, from & 0xff, from >> 8, 1, spot->card.id);
        }
    }
}
