#include "../pixels.h"
#include "../types/session.h"

GAME_FN(0x401360, THISCALL, uint32_t, Session_UnlockHosts, (Session *self)) {
    return WIN32(LeaveCriticalSection, &self->lock);
}
