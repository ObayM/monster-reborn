#include "../decomp.h"

GAME_FN(0x577a40, CDECLCALL, uint32_t, Field_ReturnToHandBy, (uint32_t p1, uint32_t p2)) {
    return CALL(Field_SendCards, p1, p2, 0xb, 0);
}
