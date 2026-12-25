#include "../decomp.h"

/* registers the cleanup/exit callback at Com_DestructCounts */
GAME_FN(0x495550, CDECLCALL, uint32_t, Com_RegisterCountsExit, (void)) {
    return CALL(Exit_Register, AT_Com_DestructCounts);
}
