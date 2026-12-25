#include "../pixels.h"
#include "../types/session.h"

/* Drops old hosts, then locks the host list and returns its sentinel. */
GAME_FN(0x401340, THISCALL, uint32_t, Session_LockHosts, (Session *self)) {
    CALL(Session_DropOldHosts, self);
    WIN32(EnterCriticalSection, &self->lock);
    return (uint32_t)(uintptr_t)&self->hosts;
}
