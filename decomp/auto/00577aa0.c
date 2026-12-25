#include "../types/duel.h"

GAME_FN(0x577aa0, CDECLCALL, uint32_t, Field_ReturnToDeckBy, (uint16_t *effect, uint32_t mask)) {
    return CALL(Field_SendCards, effect, mask, PLACE_DECK, 0);
}
