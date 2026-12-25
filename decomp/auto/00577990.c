#include "../decomp.h"

GAME_FN(0x577990, CDECLCALL, uint32_t, Place_ReturnToHandBy, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t mask = 1u << (((p2 << 4) + p3) & 31);
    uint32_t v = CALL(Field_SendCards, p1, mask, 0xb, 0x0);
    return ((v & mask) != 0) ? 1u : 0u;
}
