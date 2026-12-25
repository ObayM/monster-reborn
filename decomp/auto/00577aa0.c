#include "../decomp.h"

GAME_FN(0x577aa0, CDECLCALL, uint32_t, Field_ReturnToDeckBy, (uint32_t p1, uint32_t p2)) {
    return CALL(Field_SendCards, (uint16_t *)p1, p2, 0xd, 0);
}
