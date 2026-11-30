#include "../decomp.h"

/* constructs a small container (std::map/set-like) with a lazily allocated shared sentinel node */
GAME_FN(0x54a4a0, THISCALL, uint8_t *, sub_54a4a0, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock = 0;
    uint32_t *head;
    uint32_t *node;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL_THIS(0x5c1e2d, &lock);
    if (GAME_VAR(uint32_t *, 0xa52e88) == NULL) {
        uint32_t *p = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
        p[1] = 0;
        p[4] = 1;
        GAME_VAR(uint32_t *, 0xa52e88) = p;
        p[0] = 0;
        GAME_VAR(uint32_t *, 0xa52e88)[2] = 0;
    }
    GAME_VAR(uint32_t, 0xa52e8c) = GAME_VAR(uint32_t, 0xa52e8c) + 1;
    head = GAME_VAR(uint32_t *, 0xa52e88);
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    node[1] = (uint32_t)head;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    node = FIELD(uint32_t *, self, 4);
    node[2] = (uint32_t)node;
    CALL_THIS(0x5c1ec9, &lock);
    return self;
}
