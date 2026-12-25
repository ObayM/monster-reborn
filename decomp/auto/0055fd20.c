#include "../decomp.h"

/* std::map upper_bound: the first node whose key is greater than *key, else the head node */
GAME_FN(0x55fd20, THISCALL, uint32_t *, SoundSet_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    uint32_t *found = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)found[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    if (node != nil) {
        uint32_t target = *key;
        do {
            if (target < node[3]) {
                found = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return found;
}
