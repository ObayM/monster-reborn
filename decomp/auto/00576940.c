#include "../decomp.h"

GAME_FN(0x576940, CDECLCALL, uint32_t, Field_DestroyBy, (uint16_t *p1, uint32_t p2)) {
    return CALL(Field_SendCards, p1, p2, 0xe, 2);
}
