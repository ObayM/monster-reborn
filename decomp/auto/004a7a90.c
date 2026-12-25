#include "../decomp.h"

/* constructs a temporary in its own argument slots, then either destroys it or links it into a doubly-linked list */
GAME_FN(0x4a7a90, THISCALL, void, sub_4a7a90, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint32_t *node = STACK_ARGS(uint32_t, 0);

    CALL(RefVec_InsertN_4a7f20, self, FIELD(uint32_t, self, 8), 1, node);

    uint32_t prev = node[2];
    node[0] = 0x5dc6c8u;
    if (prev == 0)
        return;
    if (prev == (uint32_t)node) {
        CALL(sub_54a2d0, node[1]);
        return;
    }
    FIELD(uint32_t, prev, 0xc) = node[3];
    FIELD(uint32_t, node[3], 8) = node[2];
}
