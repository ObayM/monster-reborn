#include "../decomp.h"

/* std::map-style lower_bound on a locked tree: returns first node whose key (at +0xc) is >= *key, else the head node */
GAME_FN(0x4137f0, THISCALL, uint32_t *, Map_LowerBound_4137f0, (uint32_t *self, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;

    CALL(CritSec_Enter, &lock);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    nil = GAME_VAR(uint32_t *, 0x5f2fc0);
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
    CALL_THIS(AT_sub_5c1ec9, &lock);
    return result;
}
