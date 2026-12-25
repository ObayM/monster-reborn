#include "../decomp.h"

/* constructor: stores two bytes, then allocates a sentinel node (created once, global) and a self-linked node */
GAME_FN(0x4ac2d0, THISCALL, uint32_t, SurfaceSet_Construct, (uint8_t *self, uint8_t *p2, uint8_t *p3)) {
    uint32_t guard = (uint32_t)p3;
    uint32_t *node;
    uint32_t head;
    self[0] = *p3;
    self[1] = *p2;
    self[8] = 0;
    CALL(CritSec_Enter, &guard);
    if (GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)) == NULL) {
        uint32_t *h = (uint32_t *)CALL(Mem_Alloc, 0x14);
        h[1] = 0;
        h[4] = 1;
        GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)) = h;
        h[0] = 0;
        GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))[2] = 0;
    }
    Surface_RegistryNilUsers = Surface_RegistryNilUsers + 1;
    head = (uint32_t)GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil));
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = head;
    node[4] = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    ((uint32_t *)FIELD(uint32_t, self, 4))[2] = FIELD(uint32_t, self, 4);
    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint32_t)self;
}
