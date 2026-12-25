#include "../pixels.h"

/* std::map-style upper_bound on a uint key, taken under a lock object; returns the first node with key > *pkey, else the head */
GAME_FN(0x4ad090, THISCALL, uint32_t *, SurfaceSet_UpperBound, (uint32_t *self, uint32_t *pkey)) {
    uint32_t lock;
    uint32_t *match, *node, *nil;
    CALL(CritSec_Enter, &lock);
    match = (uint32_t *)self[1];
    node = (uint32_t *)match[1];
    nil = (uint32_t *)Surface_RegistryNil;
    if (node != nil) {
        uint32_t key = *pkey;
        do {
            if (key < node[3]) {
                match = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}
