#include "../decomp.h"

/* what the compiler calls for the rest of a 64-bit division */
GAME_FN(0x5c5bc0, STDCALL, uint64_t, Crt_ModuloI64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    int64_t a = (int64_t)((uint64_t)a_high << 32 | a_low);
    int64_t b = (int64_t)((uint64_t)b_high << 32 | b_low);
    return b == -1 ? 0 : a % b;
}
