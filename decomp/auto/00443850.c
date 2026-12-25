#include "../types/net_peer.h"
#include "../types/session.h"

GAME_FN(0x443850, THISCALL, void, NetPeer_UnlockHostList, (NetPeer *self)) {
    Session *session = self->session.obj;
    if (session != NULL)
        CALL(Session_UnlockHosts, session);
}
