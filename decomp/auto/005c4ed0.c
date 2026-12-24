#include "../decomp.h"

/* what the compiler calls to divide unsigned 64-bit numbers */
GAME_FN(0x5c4ed0, STDCALL, uint64_t, aulldiv_5c4ed0, (uint64_t a, uint64_t b)) {
    return a / b;
}
