#include "../types/session.h"

/* stores a pointer into a field, returning E_INVALIDARG if it is null */
GAME_FN(0x401220, THISCALL, uint32_t, Session_SetPeer, (Session *self, uint32_t peer)) {
    if (peer == 0) {
        return 0x80070057u; /* E_INVALIDARG */
    }
    self->peer = peer;
    return 0;
}
