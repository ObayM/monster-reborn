#include "../types/duel.h"

/* destroys a negated card in one place and tells whether it went to the graveyard */
GAME_FN(0x5778b0, CDECLCALL, uint32_t, Place_DestroyNegated, (Effect *effect, uint32_t player, uint32_t place)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    uint32_t sent = CALL(Field_SendCards, effect, mask, PLACE_GRAVE, 0xa);
    return (sent & mask) != 0 ? 1u : 0u;
}
