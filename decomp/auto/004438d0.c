#include "../types/net_peer.h"
#include "../pixels.h"
#include "../types/win_app.h"

/* tears down a manager: releases its sub-object and interface pointer, then drains a locked list of objects, destroying each one */
GAME_FN(0x4438d0, THISCALL, uint32_t, NetPeer_Close, (NetPeer *self)) {
    SharedRef *session = &self->session;
    VCALL(session, 0x04);

    uint32_t *peer = (uint32_t *)self->peer;
    if (peer) {
        CALL_STD(((uint32_t *)peer[0])[0x60 / 4], peer, 0);
        peer = (uint32_t *)self->peer;
        if (peer) {
            CALL_STD(((uint32_t *)peer[0])[2], peer);
            self->peer = 0;
        }
    }

    Lockable *lock = (Lockable *)&self->lock;
    CALL(Lockable_Enter, lock);

    uint32_t *sentinel = (uint32_t *)self->packets_head;
    uint32_t *cur = (uint32_t *)sentinel[0];
    while (cur != sentinel) {
        uint32_t *node = cur;
        cur = (uint32_t *)node[0];
        *(uint32_t *)node[1] = node[0];
        ((uint32_t *)node[0])[1] = node[1];
        Packet *packet = (Packet *)(node + 2);
        VCALL(packet, 0x00, 0);
        CALL(Mem_Free, node);
        self->packet_count--;
    }

    CALL(Lockable_Leave, lock);
    return 0;
}
