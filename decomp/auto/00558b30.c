#include "../decomp.h"

/* Runs a one-shot initialization guarded by the flag byte at 0xa52eb8. */
GAME_FN(0x558b30, THISCALL, void, WipeCosines_StaticDestruct, (void *self)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa52eb8);

    if ((flag & 1) == 0) {
        uint8_t enabled = Wipe_CosinesReady;

        GAME_VAR(uint8_t, 0xa52eb8) = (uint8_t)(flag | 1);
        if (enabled != 0) {
            (void)CALL(Mem_Free, Wipe_CosinesObject);
        }
    }
}
