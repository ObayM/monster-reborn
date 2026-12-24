#include "../decomp.h"

/* what the compiler calls to divide 64-bit numbers */
GAME_FN(0x5c5000, STDCALL, int64_t, alldiv_5c5000, (int64_t a, int64_t b)) {
    return a / b;
}
