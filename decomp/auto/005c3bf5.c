#include "../decomp.h"

/* stores the seed in the per-thread data's rand state and returns the pointer to it */
GAME_FN(0x5c3bf5, CDECLCALL, uint32_t, Rand_SetSeed, (uint32_t seed)) {
    uint32_t thread = CALL(Crt_GetPtd);
    FIELD(uint32_t, thread, 0x14) = seed;
    return thread;
}
