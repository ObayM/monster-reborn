#include "../decomp.h"

/* std::map-style lower_bound on a red-black tree (uint key at node+0xc), guarded by a stack lock object */
GAME_FN(0x496350, THISCALL, uint32_t *, Map_LowerBound_496350, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;
    CALL(CritSec_Enter, &lock);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    nil = GAME_VAR(uint32_t *, 0x5f3514);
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
    CALL_THIS(AT_sub_5c1ec9, &lock);
    return result;
}
