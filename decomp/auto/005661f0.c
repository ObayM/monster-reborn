#include "../decomp.h"

GAME_FN(0x5661f0, THISCALL, uint32_t *, TimerSet_UpperBound, (uint8_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *best;
    uint32_t *node;
    uint32_t *nil;

    CALL(CritSec_Enter, &guard);
    best = FIELD(uint32_t *, self, 4);
    node = (uint32_t *)best[1];
    nil = GAME_VAR(uint32_t *, ADDR(TimerSet_Nil));
    if (node != nil) {
        do {
            if (*key < node[3]) {
                best = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return best;
}
