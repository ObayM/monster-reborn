#include "../decomp.h"

/* constructor: sets two bytes, then creates the sentinel head node of an embedded tree/list, allocating the shared head on first use */
GAME_FN(0x545a20, THISCALL, uint8_t *, sub_545a20, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock;
    uint32_t zero = 0;
    uint32_t *node;
    uint32_t *head;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, &lock);
    if (GAME_VAR(uint32_t *, 0x5f6de8) == NULL) {
        node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        node[1] = zero;
        node[4] = 1;
        GAME_VAR(uint32_t *, 0x5f6de8) = node;
        node[0] = zero;
        GAME_VAR(uint32_t *, 0x5f6de8)[2] = zero;
    }
    GAME_VAR(uint32_t, 0x5f6dec) = GAME_VAR(uint32_t, 0x5f6dec) + 1;
    head = GAME_VAR(uint32_t *, 0x5f6de8);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = (uint32_t)head;
    node[4] = zero;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = zero;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(0x5c1ec9, &lock);
    return self;
}
