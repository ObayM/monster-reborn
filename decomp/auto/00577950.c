#include "../decomp.h"

GAME_FN(0x577950, CDECLCALL, uint32_t, sub_577950, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t mask = 1u << ((((p2 << 4) + p3)) & 31u);
    uint32_t v = CALL_CDECL(0x576960, p1, mask, 0xf, p4);
    return (v & mask) != 0;
}
