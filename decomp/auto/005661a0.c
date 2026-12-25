#include "../decomp.h"

/* lower_bound over the timer tree: the first node whose key is not below the given one */
GAME_FN(0x5661a0, THISCALL, uint32_t *, TimerSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard = 0;
    CALL(CritSec_Enter, &guard);
    uint32_t *match = (uint32_t *)self[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(TimerSet_Nil));
    for (uint32_t *node = (uint32_t *)match[1]; node != nil; ) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            match = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return match;
}
