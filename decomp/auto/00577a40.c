#include "../types/duel.h"

/* takes the cards of the mask back to the hand */
GAME_FN(0x577a40, CDECLCALL, uint32_t, Field_ReturnToHandBy, (Effect *effect, uint32_t mask)) {
    return CALL(Field_SendCards, effect, mask, PLACE_HAND, 0);
}
