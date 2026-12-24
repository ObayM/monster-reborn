#include "../decomp.h"

/* tests whether bit (p2 << 4) + p3 of the value produced by sub_576960 is set */
GAME_FN(0x577990, CDECLCALL, uint32_t, sub_577990_577990, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t mask = 1u << (((p2 << 4) + p3) & 31);
    uint32_t v = CALL_CDECL(0x576960, p1, mask, 0xb, 0x0);
    return ((v & mask) != 0) ? 1u : 0u;
}
