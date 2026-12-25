#include "../decomp.h"

/* one-time cleanup, guarded by bit 1 of the shared static-init byte */
GAME_FN(0x558b90, THISCALL, void, WipeNoise_StaticDestruct, (void *self)) {
    uint8_t guard = GAME_VAR(uint8_t, 0xa52eb8);

    if ((guard & 2) == 0) {
        GAME_VAR(uint8_t, 0xa52eb8) = guard | 2;
        if (Wipe_NoiseReady != 0) {
            CALL(Mem_Free, Wipe_Noise);
        }
    }
}
