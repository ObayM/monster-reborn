#include "../decomp.h"

/* std::map-style lower-bound lookup: first node whose key (at +0xc) is greater than *key, else the head node */
GAME_FN(0x413840, THISCALL, uint32_t *, DwordMap_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *res;
    uint32_t *node;
    uint32_t *nil;

    CALL(CritSec_Enter, &guard);
    res = (uint32_t *)self[1];
    nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    node = (uint32_t *)res[1];
    if (node != nil) {
        do {
            if (*key < node[3]) {
                res = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return res;
}
