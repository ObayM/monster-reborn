#include "../decomp.h"

/* zeroes a byte flag and a dword counter/pointer in the global state */
GAME_FN(0x558b70, CDECLCALL, uint32_t, WipeNoise_ConstructGlobal, (void)) {
    Wipe_NoiseReady = 0;
    Wipe_Noise = 0;
    return 0;
}
