#include "../types/net_peer.h"
#include "../types/session.h"

/* stops an ongoing host search on the bound session */
GAME_FN(0x443820, THISCALL, uint32_t, NetPeer_StopSearch, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    uint32_t window = CALL(WinApp_GetCurrentWindow);
    return CALL(Session_Close, session, window);
}
