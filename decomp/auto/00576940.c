#include "../types/duel.h"

GAME_FN(0x576940, CDECLCALL, uint32_t, Field_DestroyBy, (uint16_t *card, uint32_t places)) {
    return CALL(Field_SendCards, card, places, KIND_FLAME_SWORDSMAN, 2);
}
