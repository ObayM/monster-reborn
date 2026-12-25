#include "../types/net_peer.h"
#include "../types/session.h"

/* locks the host list of the bound session, or returns zero if there is none */
GAME_FN(0x443840, THISCALL, uint32_t, NetPeer_LockHostList, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return 0;
    return CALL(Session_LockHosts, session);
}
