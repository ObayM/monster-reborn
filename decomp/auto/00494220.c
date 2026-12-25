#include "../decomp.h"

/* forwards to the function at Lockable_Construct with a global object as its 'this' pointer */
GAME_FN(0x494220, CDECLCALL, uint32_t, ThreadTable_ConstructLock, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(ThreadTable_Lock));
}
