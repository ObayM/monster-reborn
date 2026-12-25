#include "../decomp.h"

/* initializes the singleton at ThreadTable_Lock once */
GAME_FN(0x494240, CDECLCALL, void, ThreadTable_DestructLock, (void)) {
    uint8_t flags = ThreadTable_LockExitGuard;
    if ((flags & 1) == 0) {
        ThreadTable_LockExitGuard = (uint8_t)(flags | 1);
        CALL(Lockable_Destruct, (void *)0x5f34a8);
    }
}
