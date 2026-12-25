#include "../types/net_peer.h"
#include "../pixels.h"
#include "../types/win_app.h"

/* destructor: tears down the 0x14/0x24/0x50 members, clears the list at +0x18, and releases the shared ref at +0x08 */
GAME_FN(0x443550, THISCALL, void, NetPeer_Destruct, (NetPeer *peer)) {
    uint32_t tmp = 0;
    SharedRef *session = &peer->session;
    uint32_t *head;
    uint32_t *node;

    peer->vtbl = ADDR(NetPeer_Vtable);
    CALL(NetPeer_Reset, peer);
    CALL(Com_ReleaseThread);
    CALL(Array_DestructEach, peer->player_names, 0x10, 2, AT_RefString_Tidy);
    CALL(Lockable_Destruct, (Lockable *)peer->lock);

    head = (uint32_t *)peer->packets_head;
    node = (uint32_t *)*head;
    while (node != head) {
        uint32_t *next = (uint32_t *)*node;
        CALL(List_ErasePacket, (uint8_t *)&peer->packets_alloc, &tmp, node);
        node = next;
    }
    CALL(Mem_Free, peer->packets_head);
    peer->packets_head = 0;
    peer->packet_count = 0;

    session->vtbl = ADDR(SessionRef_Vtable);
    SHARED_REF_LEAVE(session, CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1))
    session->vtbl = ADDR(BaseRef_Vtable);
}
