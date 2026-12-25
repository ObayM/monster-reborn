#include "../types/duel.h"

/* banishes the card in one place and tells whether it went */
GAME_FN(0x5778f0, CDECLCALL, uint32_t, Place_Banish, (uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t mask = 1u << (((player << 4) + place) & 31u);
    Effect effect;
    effect.from = (uint16_t)(player & 1u);
    FIELD(uint32_t, &effect, 4) = 0;
    FIELD(uint32_t, &effect, 8) = 0;
    FIELD(uint32_t, &effect, 0xc) = 0;
    effect.id = 0;
    effect.value = 0;
    uint32_t sent = CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_BANISHED, kind);
    return (sent & mask) != 0;
}
