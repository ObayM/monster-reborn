#include "../decomp.h"

/* one-time init guard: sets bit 0 of a flag and tail-calls the initializer at Lockable_Destruct */
GAME_FN(0x495500, THISCALL, void, Com_DestructLock, (void *self)) {
    uint8_t flag = Com_LockExitGuard;
    if ((flag & 1) == 0) {
        Com_LockExitGuard = (uint8_t)(flag | 1);
        CALL(Lockable_Destruct, (void *)0x5f34f8);
    }
}
