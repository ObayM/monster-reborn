#include "../decomp.h"

/* resets an object's vtable and optionally frees it */
GAME_FN(0x443e20, THISCALL, uint32_t *, Packet_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(PacketBase_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
