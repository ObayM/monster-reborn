#include "../decomp.h"

/* one-time init: sets bit 1 of a state byte and, if enabled, runs an init routine with a stored handle */
GAME_FN(0x558b90, THISCALL, void, WipeNoise_StaticDestruct, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa52eb8);
    if ((cl & 2) != 0)
        return;
    cl |= 2;
    GAME_VAR(uint8_t, 0xa52eb8) = cl;
    if (Wipe_NoiseReady != 0) {
        CALL(Mem_Free, Wipe_Noise);
    }
}
