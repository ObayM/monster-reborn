#include "../decomp.h"

/* registers the cleanup/exit callback at Cleanup_495560 */
GAME_FN(0x495550, CDECLCALL, uint32_t, RegisterExitCallback_495550, (void)) {
    return CALL(sub_5c387c, AT_Cleanup_495560);
}
