#include "../decomp.h"

/* runs a check; if it succeeds (non-negative result), runs a follow-up step on the same object */
GAME_FN(0x401240, THISCALL, uint32_t, Session_Host, (void *self)) {
    uint32_t r = CALL(Session_GetProviderCaps, self);
    if ((int32_t)r >= 0) r = CALL(Session_HostGame, self);
    return r;
}
