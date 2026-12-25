#include "../types/duel.h"

/* Moves the link the card at `spot` holds to a new target, letting go of the old one first. */
GAME_FN(0x574ac0, CDECLCALL, uint32_t, Place_MoveLinkTo, (uint32_t spot, uint32_t to)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t attached = CALL(Place_AttachedTo, player, place);
    uint32_t kind = CALL(Place_KindOfOwnLink, player, place) & 0xffff;

    if ((attached & 0xffff) == 0xffff) {
        kind = LINK_EQUIP;
    } else {
        CALL(Place_DropLink, attached & 0xff, (attached >> 8) & 0xff, spot & 0xffff, 1);
    }
    return CALL(Place_LinkCard, player, spot, to, kind);
}
