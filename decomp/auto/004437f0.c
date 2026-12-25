#include "../types/net_peer.h"
#include "../types/session.h"

/* sets the port to search on and starts the search for hosts */
GAME_FN(0x4437f0, THISCALL, uint32_t, NetPeer_FindHosts, (NetPeer *self, const uint8_t *host, uint32_t port)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    session->port = port;
    uint32_t window = CALL(WinApp_GetCurrentWindow, host);
    return CALL(Session_FindHosts, session, window, host);
}
