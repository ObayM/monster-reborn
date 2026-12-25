#include "../types/net_peer.h"
#include "../types/session.h"

/* joins the session under the given player name and host id */
GAME_FN(0x443860, THISCALL, int32_t, NetPeer_Join, (NetPeer *self, const uint8_t *name, uint32_t host_id)) {
    Session *session = self->session.obj;
    if (session == NULL)
        return (int32_t)0x80004005;

    self->is_host = 0;
    session = self->session.obj;
    CALL(Multibyte_CopyN, session->player_name, name, 0x103);
    session->player_name[0x103] = 0;

    uint32_t window = CALL(WinApp_GetCurrentWindow, host_id);
    session = self->session.obj;
    int32_t result = (int32_t)CALL(Session_Join, session, window, host_id);
    if (result >= 0)
        CALL_THIS(FIELD(uint32_t, self->session.vtbl, 4), &self->session);
    return result;
}
