#include "../pixels.h"

/* erases the timers in [first, last); when that is the whole set, empties the tree in one pass */
GAME_FN(0x565650, THISCALL, uint32_t *, TimerSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t lock, erased;

    if (self[3] != 0) {
        uint32_t *head = (uint32_t *)self[1];
        if (first == head[0] && last == (uint32_t)head) {
            uint32_t *node;
            uint32_t *next;

            CALL(CritSec_Enter, &lock);
            node = (uint32_t *)((uint32_t *)self[1])[1];
            CALL(CritSec_Enter, &last);
            if (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil))) {
                do {
                    CALL(TimerSet_FreeSubtree, self, node[2]);
                    next = (uint32_t *)node[0];
                    CALL(Mem_Free, node);
                    node = next;
                } while (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil)));
            }
            CALL_THIS(AT_CritSec_Leave, &last);

            ((uint32_t *)self[1])[1] = TimerSet_Nil;
            head = (uint32_t *)self[1];
            self[3] = 0;
            head[0] = (uint32_t)head;
            head = (uint32_t *)self[1];
            head[2] = (uint32_t)head;
            *out = *(uint32_t *)self[1];

            CALL_THIS(AT_CritSec_Leave, &lock);
            return out;
        }
    }

    {
        uint32_t cur = first;
        while (cur != last) {
            uint32_t prev = cur;
            CALL(TimerSet_Next, &first);
            CALL(Erase_0x565780, self, &erased, prev);
            cur = first;
        }
        *out = cur;
        return out;
    }
}
