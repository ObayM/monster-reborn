#include "../types/net_peer.h"
#include "../types/session.h"

/* hosts a session: copies the player name into it, sets the port and starts hosting */
GAME_FN(0x443790, THISCALL, uint32_t, NetPeer_Host, (NetPeer *self, const uint8_t *name, uint32_t port)) {
    if (self->session.obj == NULL)
        return 0x80004005;
    self->is_host = 1;

    Session *session = self->session.obj;
    CALL(Multibyte_CopyN, session->player_name, name, 0x103);
    session->player_name[0x103] = 0;

    session = self->session.obj;
    session->port = port;

    int32_t result = (int32_t)CALL(Session_Host, self->session.obj);
    if (result >= 0)
        CALL_THIS(FIELD(uint32_t, self->session.vtbl, 4), &self->session);
    return (uint32_t)result;
}
