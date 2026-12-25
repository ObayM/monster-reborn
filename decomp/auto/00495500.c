#include "../decomp.h"

/* destructs the global lock, once */
GAME_FN(0x495500, THISCALL, void, Com_DestructLock, (void *self)) {
    if (!(Com_LockExitGuard & 1)) {
        Com_LockExitGuard |= 1;
        CALL(Lockable_Destruct, &Com_Lock);
    }
}
