#include "../types/duel.h"

/* put there by Parasite Paracide, can't be discarded */
GAME_FN(0x570be0, CDECLCALL, int32_t, Hand_IsParasite, (uint32_t player, uint32_t *card)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    uint32_t serial = Card_Serial(*card);
    for (uint32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        if (link->type != LINK_CONTROL_MARK) {
            continue;
        }
        uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_PARASITE_PARACIDE);
        if (self->link_from[i] == id && link->value == serial) {
            return i + 1;
        }
    }
    return 0;
}
