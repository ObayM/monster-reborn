#include "../decomp.h"

/* calls one routine for its side effects, then tail-calls a second and returns its result */
GAME_FN(0x495520, CDECLCALL, uint32_t, Com_StaticInitCounts, (void)) {
    CALL(Com_ConstructCounts);
    return CALL(Com_RegisterCountsExit);
}
