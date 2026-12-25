#include "../types/duel.h"

/* banishes one place's card by the card of the given effect and tells whether it went */
GAME_FN(0x577950, CDECLCALL, uint32_t, Place_BanishBy, (Effect *effect, uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_BANISHED, kind);
    return (sent & mask) != 0;
}
