#include "../decomp.h"

/* one-time cleanup, guarded by bit 0 of the shared static-init byte */
GAME_FN(0x558b30, THISCALL, void, WipeCosines_StaticDestruct, (void *self)) {
    uint8_t guard = GAME_VAR(uint8_t, 0xa52eb8);

    if ((guard & 1) == 0) {
        uint8_t ready = Wipe_CosinesReady;

        GAME_VAR(uint8_t, 0xa52eb8) = guard | 1;
        if (ready != 0) {
            CALL(Mem_Free, Wipe_CosinesObject);
        }
    }
}
