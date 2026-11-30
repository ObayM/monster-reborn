#include "../decomp.h"

/* constructs a tree/map container: stores two bytes, allocates a sentinel head node (creating the shared nil node on first use) */
GAME_FN(0x48ec60, THISCALL, uint8_t *, sub_48ec60, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy = 0;
    uint32_t nil, node;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL_THIS(0x5c1e2d, &dummy);
    if (GAME_VAR(uint32_t, 0x5f3448) == 0) {
        uint32_t p = CALL_CDECL(0x54a1d0, 0x20);
        FIELD(uint32_t, p, 4) = 0;
        FIELD(uint32_t, p, 0x1c) = 1;
        GAME_VAR(uint32_t, 0x5f3448) = p;
        FIELD(uint32_t, p, 0) = 0;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3448), 8) = 0;
    }
    GAME_VAR(uint32_t, 0x5f344c) = GAME_VAR(uint32_t, 0x5f344c) + 1;
    nil = GAME_VAR(uint32_t, 0x5f3448);
    node = CALL_CDECL(0x54a1d0, 0x20);
    FIELD(uint32_t, node, 4) = nil;
    FIELD(uint32_t, node, 0x1c) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(0x5c1ec9, &dummy);
    return self;
}
