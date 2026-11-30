#include "../decomp.h"

/* constructor: stores two bytes, then allocates a sentinel node (created once, global) and a self-linked node */
GAME_FN(0x4ac2d0, THISCALL, uint32_t, sub_4ac2d0, (uint8_t *self, uint8_t *p2, uint8_t *p3)) {
    uint32_t guard = (uint32_t)p3;
    uint32_t *node;
    uint32_t head;
    self[0] = *p3;
    self[1] = *p2;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, &guard);
    if (GAME_VAR(uint32_t *, 0x5f6d88) == NULL) {
        uint32_t *h = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        h[1] = 0;
        h[4] = 1;
        GAME_VAR(uint32_t *, 0x5f6d88) = h;
        h[0] = 0;
        GAME_VAR(uint32_t *, 0x5f6d88)[2] = 0;
    }
    GAME_VAR(uint32_t, 0x5f6d8c) = GAME_VAR(uint32_t, 0x5f6d8c) + 1;
    head = (uint32_t)GAME_VAR(uint32_t *, 0x5f6d88);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = head;
    node[4] = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    ((uint32_t *)FIELD(uint32_t, self, 4))[2] = FIELD(uint32_t, self, 4);
    CALL_THIS(0x5c1ec9, &guard);
    return (uint32_t)self;
}
