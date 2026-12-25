#include "../decomp.h"

/* tree erase(first, last): clears the whole tree when the range is begin()..end(), else erases each element */
GAME_FN(0x545af0, THISCALL, uint32_t *, SpareTree_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t guard[2];
    uint32_t erased[1];
    uint32_t *head = (uint32_t *)self[1];
    if (self[3] != 0 && first == head[0] && last == (uint32_t)head) {
        uint32_t *node;
        uint32_t *next;
        CALL(CritSec_Enter, guard);
        node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        while ((uint32_t)node != SpareTree_Nil) {
            CALL(EraseAll_0x546140, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = SpareTree_Nil;
        self[3] = 0;
        head = (uint32_t *)self[1];
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, guard);
        return out;
    }
    while (first != last) {
        uint32_t position = first;
        CALL(Next_0x5461d0, &first);
        CALL(Erase_0x545c20, self, erased, position);
    }
    *out = first;
    return out;
}
