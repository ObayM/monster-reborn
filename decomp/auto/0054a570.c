#include "../decomp.h"

/* tree container erase(first, last): clears everything when the range covers the whole container, else erases one node at a time */
GAME_FN(0x54a570, THISCALL, uint32_t *, PoolTree_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t outer_guard[4];
    uint32_t inner_guard[4];
    uint32_t erased[4];
    uint32_t cur = first;
    uint32_t *head = (uint32_t *)self[1];

    if (self[3] != 0 && cur == head[0] && last == (uint32_t)head) {
        uint32_t node;
        uint32_t next;
        CALL(CritSec_Enter, outer_guard);
        node = ((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, inner_guard);
        next = node;
        if (node != PoolTree_Nil) {
            do {
                CALL(EraseAll_0x54abc0, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL(Mem_Free, node);
                node = next;
            } while (next != PoolTree_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, inner_guard);
        ((uint32_t *)self[1])[1] = PoolTree_Nil;
        self[3] = 0;
        head = (uint32_t *)self[1];
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = ((uint32_t *)self[1])[0];
        CALL_THIS(AT_CritSec_Leave, outer_guard);
        return out;
    }

    while (cur != last) {
        uint32_t old = cur;
        CALL(TreeIterator_Next, &cur);
        CALL(Erase_0x54a6a0, self, erased, old);
    }
    *out = cur;
    return out;
}
