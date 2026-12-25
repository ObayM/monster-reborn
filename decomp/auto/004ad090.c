#include "../decomp.h"

/* std::map-style upper_bound on a uint key, taken under a lock object; returns the first node with key > *pkey, else the head */
GAME_FN(0x4ad090, THISCALL, uint32_t *, Map_UpperBound_4ad090, (uint32_t *self, uint32_t *pkey)) {
    uint32_t lock;
    uint32_t *head, *res, *node;
    uint32_t nil;
    CALL(CritSec_Enter, &lock);
    head = (uint32_t *)self[1];
    res = head;
    node = (uint32_t *)head[1];
    nil = GAME_VAR(uint32_t, 0x5f6d88);
    if ((uint32_t)node != nil) {
        uint32_t key = *pkey;
        do {
            if (key < node[3]) {
                res = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while ((uint32_t)node != nil);
    }
    CALL_THIS(AT_sub_5c1ec9, &lock);
    return res;
}
