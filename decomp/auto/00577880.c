#include "../types/duel.h"

/* destroys one place's card by the card of the given effect and tells whether it went */
GAME_FN(0x577880, CDECLCALL, uint32_t, Place_DestroyBy, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_DestroyBy, effect, mask);
    return (sent & mask) != 0 ? 1u : 0u;
}
