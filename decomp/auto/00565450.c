#include "../decomp.h"

/* constructor for a map/set-like container: stores two bytes, then allocates a sentinel head node (creating the shared global head node on first use) */
GAME_FN(0x565450, THISCALL, uint8_t *, sub_565450, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard[2];
    uint32_t *head;
    uint32_t *node;
    uint32_t *parent;

    guard[0] = 0;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL_THIS(0x5c1e2d, guard);
    if (GAME_VAR(uint32_t *, 0xa53744) == NULL) {
        head = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        head[1] = 0;
        head[4] = 1;
        GAME_VAR(uint32_t *, 0xa53744) = head;
        head[0] = 0;
        GAME_VAR(uint32_t *, 0xa53744)[2] = 0;
    }
    GAME_VAR(uint32_t, 0xa53748) = GAME_VAR(uint32_t, 0xa53748) + 1;
    parent = GAME_VAR(uint32_t *, 0xa53744);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = (uint32_t)parent;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(0x5c1ec9, guard);
    return self;
}
