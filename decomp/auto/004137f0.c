#include "../decomp.h"

/* std::map-style lower_bound on a locked tree: returns first node whose key (at +0xc) is >= *key, else the head node */
GAME_FN(0x4137f0, THISCALL, uint32_t *, DwordMap_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;

    CALL(CritSec_Enter, &lock);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    if (node != nil) {
        uint32_t k = *key;
        do {
            if (node[3] < k) {
                node = (uint32_t *)node[2];
            } else {
                result = node;
                node = (uint32_t *)node[0];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return result;
}
