#include "../decomp.h"

/* sets up the lock table and registers its cleanup at exit */
GAME_FN(0x494210, CDECLCALL, uint32_t, ThreadTable_StaticInitLock, (void)) {
    CALL(ThreadTable_ConstructLock);
    return CALL(ThreadTable_RegisterLockExit);
}
