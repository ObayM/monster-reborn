#include "../decomp.h"

/* lazily initialises two global objects (at Wipe_CosinesReady and Wipe_NoiseReady) if their init flags are zero */
GAME_FN(0x558bc0, CDECLCALL, uint32_t, Wipe_EnsureTables, (void)) {
    if (Wipe_CosinesObject == 0) {
        CALL(WipeCosines_Create, 0xa52ec0);
    }
    uint32_t v = Wipe_Noise;
    if (v == 0) {
        return CALL(WipeNoise_Create, 0xa52eb0);
    }
    return v;
}
