#include "../decomp.h"

GAME_FN(0x5778b0, CDECLCALL, uint32_t, Place_DestroyNegated, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t mask = 1u << (((p2 << 4) + p3) & 31);
    uint32_t v = CALL(Field_SendCards, p1, mask, 0xe, 0xa);
    return ((v & mask) != 0) ? 1u : 0u;
}
