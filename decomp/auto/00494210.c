#include "../decomp.h"

/* calls two parameterless routines and returns the second's result */
GAME_FN(0x494210, CDECLCALL, uint32_t, ThreadTable_StaticInitLock, (void)) {
    CALL(ThreadTable_ConstructLock);
    return CALL(ThreadTable_RegisterLockExit);
}
