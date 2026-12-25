#include "../types/duel.h"

/* puts one place's card back on the deck and tells whether it went */
GAME_FN(0x577a60, CDECLCALL, uint32_t, Place_ReturnToDeckBy, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_DECK, 0);
    return (sent & mask) != 0;
}
