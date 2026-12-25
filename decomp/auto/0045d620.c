#include "../decomp.h"

/* map/set erase(first,last): if the whole non-empty range is erased, clear all nodes and reset the head; otherwise erase one by one */
GAME_FN(0x45d620, THISCALL, uint32_t *, Tree_EraseRange_45d620, (uint32_t *self, uint32_t *out, uint32_t param_3, uint32_t param_4)) {
    uint32_t tmp[2];
    if (self[3] != 0 && param_3 == *(uint32_t *)self[1] && param_4 == self[1]) {
        uint32_t node, next, *head;
        CALL(CritSec_Enter, tmp);
        node = *(uint32_t *)(self[1] + 4);
        CALL(CritSec_Enter, &param_4);
        next = node;
        if (node != GAME_VAR(uint32_t, 0x5f3338)) {
            do {
                CALL(Tree_Erase_45dc70, self, *(uint32_t *)(next + 8));
                next = *(uint32_t *)next;
                CALL(sub_54a2d0, node);
                node = next;
            } while (next != GAME_VAR(uint32_t, 0x5f3338));
        }
        CALL_THIS(AT_sub_5c1ec9, &param_4);
        *(uint32_t *)(self[1] + 4) = GAME_VAR(uint32_t, 0x5f3338);
        head = (uint32_t *)self[1];
        self[3] = 0;
        *head = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_sub_5c1ec9, tmp);
        return out;
    }
    while (param_3 != param_4) {
        uint32_t it = param_3;
        CALL(MapIter_Inc_45e000, &param_3);
        CALL(RbTree_Erase, self, tmp, it);
    }
    *out = param_3;
    return out;
}
