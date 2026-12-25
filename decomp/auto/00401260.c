#include "../types/session.h"

/* Also sets how long a silent host stays listed. */
GAME_FN(0x401260, THISCALL, int32_t, Session_GetProviderCaps, (Session *self)) {
    uint32_t caps[9];
    int32_t result;
    int i;

    for (i = 0; i < 4; i++)
        self->provider[i] = GAME_VAR(uint32_t, ADDR(Net_Dp8SpTcpipGuid) + 4 * i);

    for (i = 0; i < 9; i++)
        caps[i] = 0;
    caps[0] = 0x24;

    uint32_t peer = self->peer;
    uint32_t vtable = *(uint32_t *)peer;
    uint32_t get_caps_fn = *(uint32_t *)(vtable + PEER_GET_SP_CAPS);
    result = (int32_t)CALL_THIS(get_caps_fn, vtable, peer, self->provider, caps, 0);

    if (result >= 0) {
        self->unknown_30 = 0x01000001;
        self->host_timeout = caps[4] * 3;
        result = 0;
    }
    return result;
}
