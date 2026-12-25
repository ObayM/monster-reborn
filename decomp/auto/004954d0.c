#include "../decomp.h"

/* calls two initialization routines in sequence, returning the result of the second */
GAME_FN(0x4954d0, CDECLCALL, uint32_t, Com_StaticInitLock, (void)) {
    CALL(Com_ConstructLock);
    return CALL(Com_RegisterLockExit);
}
