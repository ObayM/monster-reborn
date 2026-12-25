#include "../pixels.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, otherwise erases one by one */
GAME_FN(0x55f140, THISCALL, uint32_t *, SoundSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    /* self[1] is the tree's header node and self[3] its size: begin() is the leftmost node, end() the header */
    if (self[3] != 0 && first == (uint32_t *)*(uint32_t *)self[1] && last == (uint32_t *)self[1]) {
        uint32_t lock[2];
        CALL(CritSec_Enter, lock);
        uint32_t *node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        while (Sound_SetNil != node) {
            uint32_t *next;
            CALL(SoundSet_EraseSubtree, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = Sound_SetNil;
        self[3] = 0;
        *(uint32_t *)self[1] = self[1];
        ((uint32_t *)self[1])[2] = self[1];
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, lock);
        return out;
    }
    while (first != last) {
        uint32_t *old = first;
        uint32_t unused;
        CALL(SoundSetIterator_Increment, &first);
        CALL(SoundSet_EraseNode, self, &unused, old);
    }
    *out = (uint32_t)first;
    return out;
}
