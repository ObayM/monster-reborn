#include "../decomp.h"

/* constructs an object from two bytes and allocates its sentinel list node (shared head node created lazily) */
GAME_FN(0x495720, THISCALL, uint32_t, sub_495720, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy[2];
    uint32_t head, node, cnt;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL_THIS(0x5c1e2d, &dummy[0]);
    if (GAME_VAR(uint32_t, 0x5f3514) == 0) {
        uint32_t n = CALL_CDECL(0x54a1d0, 0x18);
        FIELD(uint32_t, n, 4) = 0;
        FIELD(uint32_t, n, 0x14) = 1;
        GAME_VAR(uint32_t, 0x5f3514) = n;
        FIELD(uint32_t, n, 0) = 0;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3514), 8) = 0;
    }
    cnt = GAME_VAR(uint32_t, 0x5f3518);
    cnt++;
    GAME_VAR(uint32_t, 0x5f3518) = cnt;
    head = GAME_VAR(uint32_t, 0x5f3514);
    node = CALL_CDECL(0x54a1d0, 0x18);
    FIELD(uint32_t, node, 4) = head;
    FIELD(uint32_t, node, 0x14) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(0x5c1ec9, &dummy[0]);
    return (uint32_t)self;
}
