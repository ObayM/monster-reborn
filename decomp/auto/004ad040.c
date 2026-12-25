#include "../decomp.h"

/* std::map-style lower_bound under a lock guard: returns first node whose key (+0xc) >= *key, else the head */
GAME_FN(0x4ad040, THISCALL, uint32_t *, SurfaceSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;
    CALL(CritSec_Enter, &guard);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    nil = GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil));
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
    CALL_THIS(AT_CritSec_Leave, &guard);
    return result;
}
