#include "../pixels.h"

/* std::map-style lower_bound on a locked tree: returns the first node whose key (at +0xc) is >= *key, else the head node */
GAME_FN(0x4137f0, THISCALL, uint32_t *, DwordMap_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock = 0;
    CALL(CritSec_Enter, &lock);
    uint32_t *match = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)match[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    if (node != nil) {
        uint32_t wanted = *key;
        do {
            if (node[3] < wanted) {
                node = (uint32_t *)node[2];      /* right */
            } else {
                match = node;
                node = (uint32_t *)node[0];      /* left */
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}
