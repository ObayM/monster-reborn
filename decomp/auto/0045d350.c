#include "../decomp.h"

/* constructor: stores two bytes and allocates a sentinel node in a global tree/list (head created lazily) */
GAME_FN(0x45d350, THISCALL, uint32_t, sub_45d350, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard[2] = {0, 0};
    uint32_t node, head;
    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, guard);
    if (GAME_VAR(uint32_t, 0x5f3338) == 0) {
        uint32_t p = CALL_CDECL(0x54a1d0, 0x14);
        FIELD(uint32_t, p, 4) = 0;
        FIELD(uint32_t, p, 0x10) = 1;
        GAME_VAR(uint32_t, 0x5f3338) = p;
        FIELD(uint32_t, p, 0) = 0;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3338), 8) = 0;
    }
    GAME_VAR(uint32_t, 0x5f333c) = GAME_VAR(uint32_t, 0x5f333c) + 1;
    head = GAME_VAR(uint32_t, 0x5f3338);
    node = CALL_CDECL(0x54a1d0, 0x14);
    FIELD(uint32_t, node, 4) = head;
    FIELD(uint32_t, node, 0x10) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(0x5c1ec9, guard);
    return (uint32_t)self;
}
