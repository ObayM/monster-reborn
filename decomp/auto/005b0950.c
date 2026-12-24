#include "../decomp.h"

/* copies two 0x2d0-byte blocks and swaps a few 16-bit fields between the shared area at 0xa579ac and per-slot (p&1) state */
GAME_FN(0x5b0950, CDECLCALL, uint32_t, sub_5b0950_5b0950, (uint32_t p)) {
    uint32_t off = (p & 1) * 0xd44;
    uint16_t dx = GAME_VAR(uint16_t, 0xa579ae);
    uint16_t cx = FIELD(uint16_t, 0xa55d70, off);
    FIELD(uint16_t, 0xa55d6e, off) = dx;
    GAME_VAR(uint16_t, 0xa579ac) = cx;
    cx = GAME_VAR(uint16_t, 0xa579b0);
    FIELD(uint16_t, 0xa55d70, off) = cx;
    CALL_CDECL(0x5bde10, 0xa55d74, 0xa579b4, 0x2d0);
    return CALL_CDECL(0x5bde10, 0xa56ab8, 0xa57c84, 0x2d0);
}
