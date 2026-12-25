#include "../types/duel.h"

GAME_FN(0x577c60, CDECLCALL, uint32_t, Place_SendToGraveBy, (uint16_t *effect, uint32_t player, uint32_t place)) {
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, effect, bit, PLACE_GRAVE, 0) & bit) != 0;
}
