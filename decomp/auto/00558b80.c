#include "../decomp.h"

/* registers WipeNoise_StaticDestruct with the C library's atexit */
GAME_FN(0x558b80, CDECLCALL, uint32_t, WipeNoise_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeNoise_StaticDestruct);
}
