#include "../decomp.h"

/* CRT-style locked wrapper: lock(arg), call worker(arg, a, b), unlock(arg) */
GAME_FN(0x5c5767, CDECLCALL, uint32_t, sub_5c5767, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r;
    CALL_CDECL(0x5cae9b, p1);
    r = CALL_CDECL(0x5c5793, p1, p2, p3);
    CALL_CDECL(0x5caeed, p1);
    return r;
}
