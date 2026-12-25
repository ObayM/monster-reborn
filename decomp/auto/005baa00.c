#include "../types/duel.h"

/* What the menu may offer for a card: use it where it lies, or look into one of the piles */
GAME_FN(0x5baa00, CDECLCALL, uint32_t, Chain_GetActions, (uint32_t card, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t res;
    switch (place) {
    case PLACE_MONSTER:
    case PLACE_SPELL:
        res = CALL(Chain_CanUseAt, card, SEATS.viewer, player, place + index);
        if (res != 0)
            return (res & 0xffff0000) | (1 << MENU_ACTIVATE);
        return 0;
    case PLACE_HAND:
        res = CALL(Chain_CanUseInHand, card, player, index);
        if (res != 0)
            return (res & 0xffff0000) | (1 << MENU_ACTIVATE);
        return 0;
    case PLACE_FUSION:
    case PLACE_DECK:
    case PLACE_GRAVE:
    case PLACE_BANISHED:
        return CALL(Menu_CanViewPile, player, place);
    default:
        return place & 0xffff0000;
    }
}
