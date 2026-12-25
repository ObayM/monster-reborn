#include "../decomp.h"

/* std::list-like push_back: allocates a 12-byte node, links it before the sentinel, stores value, bumps count.
 * The last link goes through the node's own prev field, so an empty list (NULL tail) links the node to itself. */
GAME_FN(0x5493a0, THISCALL, void, List_PushBack, (uint32_t *self, uint32_t value)) {
    uint32_t *sentinel = (uint32_t *)self[1];
    uint32_t *tail = (uint32_t *)sentinel[1];
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    node[0] = sentinel ? (uint32_t)sentinel : (uint32_t)node;
    node[1] = tail ? (uint32_t)tail : (uint32_t)node;
    sentinel[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != NULL) {
        node[2] = value;
    }
    self[2] = self[2] + 1;
}
