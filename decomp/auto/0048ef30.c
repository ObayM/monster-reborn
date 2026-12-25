#include "../decomp.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases node by node */
GAME_FN(0x48ef30, THISCALL, uint32_t *, PluginSet_EraseRange, (uint8_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    uint32_t dummy1 = 0, dummy2 = 0;
    uint32_t tmp = 0;
    uint32_t *head = FIELD(uint32_t *, self, 4);
    if (FIELD(uint32_t, self, 0xc) != 0 && (uint32_t *)first == (uint32_t *)head[0] && (uint32_t *)last == head) {
        uint32_t *node, *next;
        uint32_t nil;
        CALL(CritSec_Enter, &dummy1);
        node = (uint32_t *)head[1];
        CALL(CritSec_Enter, &dummy2);
        nil = PluginSet_Nil;
        if ((uint32_t)node != nil) {
            do {
                CALL(EraseAll_0x48f620, self, node[2]);
                next = (uint32_t *)node[0];
                CALL_THIS(*(uint32_t *)node[3], (uint32_t)(node + 3), 0);
                CALL(Mem_Free, node);
                node = next;
            } while ((uint32_t)next != PluginSet_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &dummy2);
        head = FIELD(uint32_t *, self, 4);
        head[1] = PluginSet_Nil;
        head = FIELD(uint32_t *, self, 4);
        FIELD(uint32_t, self, 0xc) = 0;
        head[0] = (uint32_t)head;
        head = FIELD(uint32_t *, self, 4);
        head[2] = (uint32_t)head;
        head = FIELD(uint32_t *, self, 4);
        *out = head[0];
        CALL_THIS(AT_CritSec_Leave, &dummy1);
        return out;
    }
    while (first != last) {
        uint32_t *old = first;
        CALL(Next_0x48f070, &first);
        CALL(Erase_0x48f120, self, &tmp, old);
    }
    *out = (uint32_t)first;
    return out;
}
