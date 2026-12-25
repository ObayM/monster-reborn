#include "../decomp.h"

/* std::map<uint,...>::lower_bound-style lookup: returns first node whose key is not less than *key, else the head node */
GAME_FN(0x55fd20, THISCALL, uint32_t *, SoundSet_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;
    uint32_t *res;
    uint32_t *node;
    uint32_t *nil;
    uint32_t k;

    CALL(CritSec_Enter, &lock);
    res = (uint32_t *)self[1];
    node = (uint32_t *)res[1];
    nil = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    if (node != nil) {
        k = *key;
        do {
            if (k < node[3]) {
                res = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return res;
}
