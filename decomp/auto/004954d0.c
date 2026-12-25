#include "../decomp.h"

/* constructs the global lock, then registers its destructor to run at exit */
GAME_FN(0x4954d0, CDECLCALL, uint32_t, Com_StaticInitLock, (void)) {
    CALL(Com_ConstructLock);
    return CALL(Com_RegisterLockExit);
}
