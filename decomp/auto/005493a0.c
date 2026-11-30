#include "../decomp.h"

/* std::list-like push_back: allocates a 12-byte node, links it before the sentinel, stores value, bumps count */
GAME_FN(0x5493a0, THISCALL, void, List_PushBack_5493a0, (uint32_t *self, uint32_t value)) {
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *tail = (uint32_t *)head[1];
    uint32_t *node = (uint32_t *)CALL_CDECL(0x54a1d0, 0xc);
    node[0] = head ? (uint32_t)head : (uint32_t)node;
    node[1] = tail ? (uint32_t)tail : (uint32_t)node;
    head[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != NULL) {
        node[2] = value;
    }
    self[2] = self[2] + 1;
}
