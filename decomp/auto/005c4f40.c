#include "../decomp.h"

/* what the compiler calls to multiply 64-bit numbers */
GAME_FN(0x5c4f40, STDCALL, uint64_t, allmul_5c4f40, (uint64_t a, uint64_t b)) {
    return a * b;
}
