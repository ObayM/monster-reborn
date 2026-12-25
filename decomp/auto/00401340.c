#include "../decomp.h"

/* initializes a lock/object and enters its critical section, returning pointer to member at 0x254 */
GAME_FN(0x401340, THISCALL, uint32_t, Session_LockHosts, (uint32_t self)) {
    CALL(Session_DropOldHosts, self);
    WIN32(EnterCriticalSection, self + 0x8);
    return self + 0x254;
}
