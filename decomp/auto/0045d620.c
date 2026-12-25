#include "../decomp.h"

/* map/set erase(first,last): if the whole non-empty range is erased, clear all nodes and reset the head; otherwise erase one by one */
GAME_FN(0x45d620, THISCALL, uint32_t *, ObjectSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t param_3, uint32_t param_4)) {
    uint32_t tmp[2];
    if (self[3] != 0 && param_3 == *(uint32_t *)self[1] && param_4 == self[1]) {
        uint32_t node, next, *head;
        CALL(CritSec_Enter, tmp);
        node = *(uint32_t *)(self[1] + 4);
        CALL(CritSec_Enter, &param_4);
        next = node;
        if (node != ObjectSet_Nil) {
            do {
                CALL(ObjectSet_DestroySubtree, self, *(uint32_t *)(next + 8));
                next = *(uint32_t *)next;
                CALL(Mem_Free, node);
                node = next;
            } while (next != ObjectSet_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &param_4);
        *(uint32_t *)(self[1] + 4) = ObjectSet_Nil;
        head = (uint32_t *)self[1];
        self[3] = 0;
        *head = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, tmp);
        return out;
    }
    while (param_3 != param_4) {
        uint32_t it = param_3;
        CALL(ObjectSet_NextNode, &param_3);
        CALL(ObjectSet_EraseNode, self, tmp, it);
    }
    *out = param_3;
    return out;
}
