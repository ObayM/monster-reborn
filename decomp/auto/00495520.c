#include "../decomp.h"

/* constructs the counts map, then registers its cleanup to run at exit */
GAME_FN(0x495520, CDECLCALL, uint32_t, Com_StaticInitCounts, (void)) {
    CALL(Com_ConstructCounts);
    return CALL(Com_RegisterCountsExit);
}
