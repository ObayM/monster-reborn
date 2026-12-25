#include "../decomp.h"

/* lazily initialises the cosines and noise tables if they are not built yet */
GAME_FN(0x558bc0, CDECLCALL, uint32_t, Wipe_EnsureTables, (void)) {
    if (Wipe_CosinesObject == 0) {
        CALL(WipeCosines_Create, ADDR(Wipe_CosinesReady));
    }
    if (Wipe_Noise == 0) {
        return CALL(WipeNoise_Create, ADDR(Wipe_NoiseReady));
    }
    return Wipe_Noise;
}
