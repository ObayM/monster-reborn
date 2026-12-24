#include "../decomp.h"

/* what the compiler calls for the rest of an unsigned 64-bit division */
GAME_FN(0x5ca170, STDCALL, uint64_t, aullrem_5ca170, (uint64_t a, uint64_t b)) {
    return a % b;
}
