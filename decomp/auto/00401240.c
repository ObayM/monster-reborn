#include "../types/session.h"

/* runs a check; if it succeeds (non-negative result), runs a follow-up step on the same object */
GAME_FN(0x401240, THISCALL, uint32_t, Session_Host, (Session *self)) {
    uint32_t result = CALL(Session_GetProviderCaps, self);
    if ((int32_t)result >= 0) {
        result = CALL(Session_HostGame, self);
    }
    return result;
}
