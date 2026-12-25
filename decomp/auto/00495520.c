#include "../decomp.h"

/* calls one routine for its side effects, then tail-calls a second and returns its result */
GAME_FN(0x495520, CDECLCALL, uint32_t, sub_495520, (void)) {
    CALL(sub_495530);
    return CALL(RegisterExitCallback_495550);
}
