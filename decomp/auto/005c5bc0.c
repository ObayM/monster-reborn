#include "../decomp.h"

/* what the compiler calls for the rest of a 64-bit division */
GAME_FN(0x5c5bc0, STDCALL, int64_t, allrem_5c5bc0, (int64_t a, int64_t b)) {
    return a % b;
}
