#include "../decomp.h"

/* calls 0x5700f0 with (p1, 0xb, p2, p3), then 0x5759a0 with (p1, p2, result, p3) */
GAME_FN(0x575970, CDECLCALL, uint32_t, sub_575970_575970, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r = CALL_CDECL(0x5700f0, p1, 0xb, p2, p3);
    return CALL_CDECL(0x5759a0, p1, p2, r, p3);
}
