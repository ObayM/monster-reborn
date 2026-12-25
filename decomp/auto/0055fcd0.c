#include "../decomp.h"

/* std::map lower_bound: the first node whose key is not less than *key, else the head node */
GAME_FN(0x55fcd0, THISCALL, uint32_t *, SoundSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    uint32_t *found = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)found[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    while (node != nil) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            found = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return found;
}
