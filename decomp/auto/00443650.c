#include "../types/net_peer.h"
#include "../types/session.h"

/* initializes the peer: creates the DirectPlay COM object, registers the callback and builds the Session */
GAME_FN(0x443650, THISCALL, uint32_t, NetPeer_Initialize, (NetPeer *self)) {
    CALL(NetPeer_Reset, self);

    WIN32(InterlockedExchange, &self->player_count, 0);
    uint8_t com_ready = self->com_ready;
    self->player_ids[1] = 0;
    self->player_ids[0] = 0;
    if (com_ready == 0) {
        return 0x80004005;
    }

    uint32_t hr = WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Peer), 0, 1, ADDR(Net_IidDplay8Peer), &self->peer);
    if ((int32_t)hr < 0) {
        return hr;
    }

    uint32_t peer = self->peer;
    uint32_t peer_vtable = *(uint32_t *)peer;
    hr = CALL_STD(((uint32_t *)peer_vtable)[3], peer, 0, AT_NetPeer_Callback, 1);
    if ((int32_t)hr < 0) {
        return hr;
    }

    void *memory = (void *)CALL(Mem_Alloc, 0x2a0);
    Session *session = NULL;
    if (memory != NULL) {
        uint32_t instance = WinApp_Instance;
        uint32_t window = CALL(WinApp_GetCurrentWindow, ADDR(NetPeer_AppGuid));
        session = (Session *)CALL(Session_Construct, memory, instance, window, ADDR(NetPeer_AppGuid));
    }

    SharedRef *session_ref = &self->session;
    uint32_t ref_vtable = session_ref->vtbl;
    CALL_THIS(((uint32_t *)ref_vtable)[1], session_ref);

    if (session != NULL) {
        self->session.obj = session;
        self->session.prev = session_ref;
        self->session.next = session_ref;
    }

    uint32_t peer_now = self->peer;
    Session *current = (Session *)self->session.obj;
    CALL(Session_SetPeer, current, peer_now);

    Session *live = (Session *)self->session.obj;
    live->max_players = 2;
    return 0;
}
