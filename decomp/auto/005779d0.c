#include "../types/duel.h"

/* takes one place's card of the given card back to the hand and tells whether it went */
GAME_FN(0x5779d0, CDECLCALL, uint32_t, Place_ReturnToHand, (uint32_t player, uint32_t place, uint32_t other, uint32_t card)) {
    Effect effect;
    FIELD(uint32_t, &effect, 4) = 0;
    FIELD(uint32_t, &effect, 8) = 0;
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    FIELD(uint32_t, &effect, 0xc) = 0;
    effect.id = (uint16_t)card;
    effect.from = (uint16_t)(((uint32_t)(uint8_t)other ^ (uint32_t)(uint8_t)player) & 1u);
    effect.value = 0;
    uint32_t sent = CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_HAND, 0);
    return (sent & mask) != 0 ? 1u : 0u;
}
