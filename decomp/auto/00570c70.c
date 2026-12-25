#include "../types/duel.h"

/* taken with Graverobber */
GAME_FN(0x570c70, CDECLCALL, int32_t, Player_FindStolenCard, (uint32_t player, uint32_t serial)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    uint16_t stolen = (uint16_t)serial;
    for (uint32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        if (link->type != LINK_MARK) {
            continue;
        }
        uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_GRAVEROBBER);
        if (self->link_from[i] == id && link->value == stolen) {
            return i + 1;
        }
    }
    return 0;
}
