#include "../decomp.h"

/* registers the lock destructor to run at exit */
GAME_FN(0x4954f0, CDECLCALL, uint32_t, Com_RegisterLockExit, (void)) {
    return CALL(Exit_Register, AT_Com_DestructLock);
}
