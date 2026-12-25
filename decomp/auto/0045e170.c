#include "../decomp.h"

/* std::map-style lower_bound: returns the first node whose key (at +0xc) is >= *key, or the head node if none */
GAME_FN(0x45e170, THISCALL, uint32_t *, ObjectSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t *result;
    uint32_t *node;
    uint32_t *sentinel;
    CALL(CritSec_Enter, &guard);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    sentinel = GAME_VAR(uint32_t *, ADDR(ObjectSet_Nil));
    if (node != sentinel) {
        uint32_t k = *key;
        do {
            if (node[3] < k) {
                node = (uint32_t *)node[2];
            } else {
                result = node;
                node = (uint32_t *)node[0];
            }
        } while (node != sentinel);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return result;
}
