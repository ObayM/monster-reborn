#include "../decomp.h"

GAME_FN(0x577950, CDECLCALL, uint32_t, Place_BanishBy, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t mask = 1u << ((((p2 << 4) + p3)) & 31u);
    uint32_t v = CALL(Field_SendCards, p1, mask, 0xf, p4);
    return (v & mask) != 0;
}
