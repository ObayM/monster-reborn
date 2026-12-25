#include "../decomp.h"

/* clears some state and then tail-calls another routine, returning its result */
GAME_FN(0x558b60, CDECLCALL, uint32_t, WipeNoise_StaticInit, (void)) {
    CALL(WipeNoise_ConstructGlobal);
    return CALL(WipeNoise_AtExit);
}
