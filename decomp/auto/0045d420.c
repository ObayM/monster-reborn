#include "../decomp.h"

/* constructor: stores two bytes, then allocates a sentinel node for a list, creating the shared global head node on first use */
GAME_FN(0x45d420, THISCALL, uint8_t *, sub_45d420, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard = 0;
    uint32_t *head;
    uint32_t *node;
    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, &guard);
    if (GAME_VAR(uint32_t *, 0x5f2fc0) == (uint32_t *)0) {
        uint32_t *h = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        h[1] = 0;
        h[4] = 1;
        GAME_VAR(uint32_t *, 0x5f2fc0) = h;
        h[0] = 0;
        GAME_VAR(uint32_t *, 0x5f2fc0)[2] = 0;
    }
    GAME_VAR(uint32_t, 0x5f3340) = GAME_VAR(uint32_t, 0x5f3340) + 1;
    head = GAME_VAR(uint32_t *, 0x5f2fc0);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = (uint32_t)head;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(0x5c1ec9, &guard);
    return self;
}
