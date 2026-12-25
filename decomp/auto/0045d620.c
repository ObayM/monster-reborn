#include "../decomp.h"

/* map/set erase(first,last): if the whole non-empty range is erased, clear all nodes and reset the head; otherwise erase one by one */
GAME_FN(0x45d620, THISCALL, uint32_t *, ObjectSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t scratch[2];
    if (self[3] != 0 && first == *(uint32_t *)self[1] && last == self[1]) {
        uint32_t node, next, *head;
        CALL(CritSec_Enter, scratch);
        node = *(uint32_t *)(self[1] + 4);
        CALL(CritSec_Enter, &last);   /* the spent `last` iterator slot serves as the second guard */
        next = node;
        if (node != ObjectSet_Nil) {
            do {
                CALL(ObjectSet_DestroySubtree, self, *(uint32_t *)(next + 8));
                next = *(uint32_t *)next;
                CALL(Mem_Free, node);
                node = next;
            } while (next != ObjectSet_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        *(uint32_t *)(self[1] + 4) = ObjectSet_Nil;
        head = (uint32_t *)self[1];
        self[3] = 0;
        *head = (uint32_t)head;
        head[2] = (uint32_t)head;
        head = (uint32_t *)self[1];
        *out = *head;
        CALL_THIS(AT_CritSec_Leave, scratch);
        return out;
    }
    while (first != last) {
        uint32_t it = first;
        CALL(ObjectSet_NextNode, &first);
        CALL(ObjectSet_EraseNode, self, scratch, it);
    }
    *out = first;
    return out;
}
