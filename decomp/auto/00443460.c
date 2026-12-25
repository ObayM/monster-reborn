#include "../types/net_peer.h"
#include "../pixels.h"

/* constructor for the NetPeer singleton: an empty session reference, an empty packet list,
 * the lock, the two player name strings, then COM setup */
GAME_FN(0x443460, THISCALL, uint32_t *, NetPeer_Construct, (NetPeer *self)) {
    self->session.obj = NULL;
    self->session.vtbl = ADDR(SessionRef_Vtable);
    self->session.prev = NULL;
    self->session.next = NULL;
    self->packets_alloc = 0;

    uint32_t *sentinel = (uint32_t *)CALL(Mem_Alloc, 0x20);
    sentinel[0] = (uint32_t)sentinel;
    sentinel[1] = (uint32_t)sentinel;
    self->packets_head = (uint32_t)sentinel;
    self->packet_count = 0;

    CALL(Lockable_Construct, self->lock);
    CALL(Array_ConstructEach, self->player_names, 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);

    self->vtbl = ADDR(NetPeer_Vtable);
    Net_Object = self;
    self->peer = 0;
    self->is_host = 0;

    if (CALL(Com_InitThread) != 0) {
        self->com_ready = 0;
        return (uint32_t *)self;
    }
    self->com_ready = 1;
    return (uint32_t *)self;
}
