#include "../decomp.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one element at a time */
GAME_FN(0x565650, THISCALL, uint32_t *, Tree_EraseRange_565650, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t lock1, retbuf;

    if (self[3] != 0) {
        uint32_t *head = (uint32_t *)self[1];
        if (first == head[0] && last == (uint32_t)head) {
            uint32_t *node;
            uint32_t *next;

            CALL(CritSec_Enter, &lock1);
            node = (uint32_t *)((uint32_t *)self[1])[1];
            CALL(CritSec_Enter, &last);
            if (node != GAME_VAR(uint32_t *, 0xa53744)) {
                do {
                    CALL(Tree_Erase_565ca0, self, node[2]);
                    next = (uint32_t *)node[0];
                    CALL(sub_54a2d0, node);
                    node = next;
                } while (node != GAME_VAR(uint32_t *, 0xa53744));
            }
            CALL_THIS(AT_sub_5c1ec9, &last);

            ((uint32_t *)self[1])[1] = GAME_VAR(uint32_t, 0xa53744);
            head = (uint32_t *)self[1];
            self[3] = 0;
            head[0] = (uint32_t)head;
            head = (uint32_t *)self[1];
            head[2] = (uint32_t)head;
            *out = *(uint32_t *)self[1];

            CALL_THIS(AT_sub_5c1ec9, &lock1);
            return out;
        }
    }

    {
        uint32_t cur = first;
        while (cur != last) {
            uint32_t prev = cur;
            CALL(MapIter_Increment_566030, &first);
            CALL(Erase_0x565780, self, &retbuf, prev);
            cur = first;
        }
        *out = cur;
        return out;
    }
}
