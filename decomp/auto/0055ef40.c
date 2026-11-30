#include "../decomp.h"

/* constructor: sets two bytes from args, and creates a list sentinel node (shared global head node, refcount-like counter at 0xa5370c) */
GAME_FN(0x55ef40, THISCALL, uint8_t *, sub_55ef40, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy = 0;
    uint32_t *p;
    uint32_t *head;
    uint32_t *node;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, &dummy);
    if (GAME_VAR(uint32_t *, 0xa53708) == 0) {
        p = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        p[1] = 0;
        p[4] = 1;
        GAME_VAR(uint32_t *, 0xa53708) = p;
        p[0] = 0;
        GAME_VAR(uint32_t *, 0xa53708)[2] = 0;
    }
    GAME_VAR(uint32_t, 0xa5370c) = GAME_VAR(uint32_t, 0xa5370c) + 1;
    head = GAME_VAR(uint32_t *, 0xa53708);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = (uint32_t)head;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    node = FIELD(uint32_t *, self, 4);
    node[2] = (uint32_t)node;
    CALL_THIS(0x5c1ec9, &dummy);
    return self;
}
