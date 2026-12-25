#include "../types/duel.h"

/* the cards in the places of the mask (16 bits per player), destroyed by this player's card */
GAME_FN(0x5777f0, CDECLCALL, uint32_t, Field_Destroy, (uint32_t player, uint32_t card, uint32_t mask)) {
    volatile Effect effect;
    FIELD(uint32_t, &effect, 4) = 0;    /* flags and the first target */
    effect.id = (uint16_t)card;
    effect.from = (uint16_t)(player & 1u);
    FIELD(uint32_t, &effect, 8) = 0;    /* the next two targets */
    FIELD(uint32_t, &effect, 0xc) = 0;  /* the last two targets */
    effect.value = 0;
    return CALL(Field_SendCards, (uint32_t)(uintptr_t)&effect, mask, PLACE_GRAVE, 2);
}
