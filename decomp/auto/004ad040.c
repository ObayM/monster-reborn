#include "../pixels.h"

/* std::map-style lower_bound under a lock guard: returns first node whose key (+0xc) >= *key, else the head */
GAME_FN(0x4ad040, THISCALL, uint32_t *, SurfaceSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;
    uint32_t *match, *node, *nil;
    CALL(CritSec_Enter, &lock);
    match = (uint32_t *)self[1];
    node = (uint32_t *)match[1];
    nil = (uint32_t *)Surface_RegistryNil;
    if (node != nil) {
        uint32_t wanted = *key;
        do {
            if (node[3] < wanted) {
                node = (uint32_t *)node[2];
            } else {
                match = node;
                node = (uint32_t *)node[0];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}
