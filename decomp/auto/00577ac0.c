#include "../types/duel.h"

/* into the deck of the player who doesn't have it now */
GAME_FN(0x577ac0, CDECLCALL, uint32_t, Place_SendToOtherDeckBy, (uint16_t *card, uint32_t player, uint32_t place)) {
    uint32_t owner = PLACE_OF(player, place)->card.owner;
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, card, bit, PLACE_DECK, owner == player ? 0x20000 : 0) & bit) != 0;
}
