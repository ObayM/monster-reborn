#include "../decomp.h"

/* registers the cleanup/exit callback at 0x495560 */
GAME_FN(0x495550, CDECLCALL, uint32_t, RegisterExitCallback_495550, (void)) {
    return CALL_CDECL(0x5c387c, 0x495560);
}
