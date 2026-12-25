#include "../decomp.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, otherwise erases one by one */
GAME_FN(0x55f140, THISCALL, uint32_t *, SoundSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    if (self[3] != 0 && first == (uint32_t *)*(uint32_t *)self[1] && last == (uint32_t *)self[1]) {
        uint32_t tmp[2];
        uint32_t *node;
        CALL(CritSec_Enter, tmp);
        node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        if (node != GAME_VAR(uint32_t *, ADDR(Sound_SetNil))) {
            uint32_t *n = node;
            do {
                uint32_t *next;
                CALL(SoundSet_EraseSubtree, self, n[2]);
                next = (uint32_t *)n[0];
                CALL(Mem_Free, n);
                n = next;
            } while (n != GAME_VAR(uint32_t *, ADDR(Sound_SetNil)));
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = Sound_SetNil;
        self[3] = 0;
        *(uint32_t *)self[1] = self[1];
        ((uint32_t *)self[1])[2] = self[1];
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, tmp);
        return out;
    }
    while (first != last) {
        uint32_t *old = first;
        uint32_t tmp;
        CALL(SoundSetIterator_Increment, &first);
        CALL(SoundSet_EraseNode, self, &tmp, old);
    }
    *out = (uint32_t)first;
    return out;
}
