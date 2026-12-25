#include "../pixels.h"

/* std::map-style lower_bound on a red-black tree, keyed by the uint32 at node+0xc, guarded by a stack lock.
 * Walking from the root: node[0] is the left child, node[2] the right, node[3] the key. */
GAME_FN(0x496350, THISCALL, uint32_t *, ComMap_LowerBound, (uint32_t *tree, uint32_t *key)) {
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *match = (uint32_t *)tree[1];   /* the head; its parent, the root, is the search start */
    uint32_t *node = (uint32_t *)match[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(ComMap_Nil));
    while (node != nil) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            match = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}
