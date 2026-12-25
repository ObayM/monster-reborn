#include "../types/duel.h"

/* is one of the player's cards in this place on the chain, or waiting to be chained there.
 * Spell and field cards only count while the card itself is used, not for its lasting effect */
GAME_FN(0x57ea00, CDECLCALL, uint32_t, Place_IsInChain, (uint32_t player, int32_t place)) {
    /* spell and field cards only count while the card itself is used, not for its lasting effect */
    int32_t itself_only = (place >= PLACE_SPELL && place <= PLACE_FIELD) ? 1 : 0;

    int32_t count = (int32_t)Chain_Count;
    for (int32_t i = 0; i < count; i++) {
        uint16_t from = *(uint16_t *)(ADDR(Chain_LinkFrom) + i * 0x14);
        if (((uint32_t)(from & 1) == player) &&
            ((uint32_t)((from >> 1) & 0x1f) == (uint32_t)place)) {
            if (!itself_only || (from & 0x3000) == 0) {
                return 1;
            }
        }
    }

    count = (int32_t)Waiting_Count;
    for (int32_t i = 0; i < count; i++) {
        uint16_t from = *(uint16_t *)(ADDR(Waiting_From) + i * 0x14);
        if (((uint32_t)(from & 1) == player) &&
            ((uint32_t)((from >> 1) & 0x1f) == (uint32_t)place)) {
            if (!itself_only || (from & 0x3000) == 0) {
                return 1;
            }
        }
    }

    return 0;
}
