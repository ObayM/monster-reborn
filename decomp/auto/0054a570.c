#include "../decomp.h"

/* tree container erase(first, last): clears everything when the range covers the whole container, else erases one node at a time */
GAME_FN(0x54a570, THISCALL, uint32_t *, Tree_EraseRange_54a570, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t tmpA[4];
    uint32_t tmpB[4];
    uint32_t tmpC[4];
    uint32_t cur = first;
    uint32_t *head = (uint32_t *)self[1];

    if (self[3] != 0 && cur == head[0] && last == (uint32_t)head) {
        uint32_t node;
        uint32_t next;
        CALL(CritSec_Enter, tmpA);
        node = ((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, tmpB);
        next = node;
        if (node != GAME_VAR(uint32_t, 0xa52e88)) {
            do {
                CALL(EraseAll_0x54abc0, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL(sub_54a2d0, node);
                node = next;
            } while (next != GAME_VAR(uint32_t, 0xa52e88));
        }
        CALL_THIS(AT_sub_5c1ec9, tmpB);
        ((uint32_t *)self[1])[1] = GAME_VAR(uint32_t, 0xa52e88);
        self[3] = 0;
        head = (uint32_t *)self[1];
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = ((uint32_t *)self[1])[0];
        CALL_THIS(AT_sub_5c1ec9, tmpA);
        return out;
    }

    while (cur != last) {
        uint32_t old = cur;
        CALL(TreeIterator_Next, &cur);
        CALL(Erase_0x54a6a0, self, tmpC, old);
    }
    *out = cur;
    return out;
}
