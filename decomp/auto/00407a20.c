#include "../decomp.h"

/* periodic tick: every 128 counts of the low 7 bits of the flag word, call two helpers and bump the counter */
GAME_FN(0x407a20, CDECLCALL, void, sub_407a20_407a20, (void)) {
    uint32_t w = GAME_VAR(uint16_t, 0xa550a6);
    uint32_t b = GAME_VAR(uint32_t, 0xa57860);
    uint32_t a = GAME_VAR(uint32_t, 0xa57850);
    uint32_t lo = w & 0xff;
    uint32_t hi = w >> 8;
    if ((GAME_VAR(uint8_t, 0xa558ac) & 0x7f) == 0) {
        CALL_CDECL(0x5b8210, 0);
        CALL_CDECL(0x413ba0, a, b, lo, hi);
        uint32_t f = GAME_VAR(uint32_t, 0xa558ac);
        f ^= ((f + 1) ^ f) & 0x7f;
        GAME_VAR(uint32_t, 0xa558ac) = f;
    }
    if (CALL_CDECL(0x413b80) == 0) {
        GAME_VAR(uint32_t, 0xa558ac) = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
    }
}
