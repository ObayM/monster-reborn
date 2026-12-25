#include "../decomp.h"

/* copies a range of 0x10-byte elements using FUN_422370, returning the end pointer */
GAME_FN(0x422300, STDCALL, uint32_t, Vector_CopyLanGames, (uint32_t src_begin, uint32_t src_end, uint32_t dst)) {
    uint32_t s = src_begin;
    uint32_t d = dst;
    while (s != src_end) {
        CALL(SharedRef_CopyLanGame, d, s);
        s += 0x10;
        d += 0x10;
    }
    return d;
}
