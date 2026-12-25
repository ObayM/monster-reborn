#include "../decomp.h"

/* constructor for a singleton-style object (stores itself in global Net_Object) */
GAME_FN(0x443460, THISCALL, uint32_t *, NetPeer_Construct, (uint32_t *self)) {
    uint8_t local_11 = 0;
    uint32_t *node;
    uint32_t r;

    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x08) = ADDR(SessionRef_Vtable);
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = local_11;
    node = (uint32_t *)CALL(Mem_Alloc, 0x20);
    node[0] = (uint32_t)node;
    node[1] = (uint32_t)node;
    FIELD(uint32_t, self, 0x1c) = (uint32_t)node;
    FIELD(uint32_t, self, 0x20) = 0;
    CALL(Lockable_Construct, (uint8_t *)self + 0x24);
    CALL(Array_ConstructEach, (uint8_t *)self + 0x50, 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);
    FIELD(uint32_t, self, 0x00) = ADDR(NetPeer_Vtable);
    Net_Object = (NetPeer *)((uint32_t)self);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint8_t, self, 0x41) = 0;
    r = CALL(Com_InitThread);
    if (r != 0) {
        FIELD(uint8_t, self, 0x40) = 0;
        return self;
    }
    FIELD(uint8_t, self, 0x40) = 1;
    return self;
}
