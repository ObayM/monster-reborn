#include "../decomp.h"

/* std::map-style lower_bound: returns the first node whose key (at +0xc) is >= *key, or the head node if none */
GAME_FN(0x5661a0, THISCALL, uint32_t *, Map_LowerBound_5661a0, (uint32_t *self, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;
    CALL(CritSec_Enter, &guard);
    result = (uint32_t *)self[1];
    nil = GAME_VAR(uint32_t *, 0xa53744);
    node = (uint32_t *)result[1];
    if (node != nil) {
        do {
            if (node[3] < *key) {
                node = (uint32_t *)node[2];
            } else {
                result = node;
                node = (uint32_t *)node[0];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_sub_5c1ec9, &guard);
    return result;
}
