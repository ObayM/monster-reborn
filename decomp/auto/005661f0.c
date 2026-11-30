#include "../decomp.h"

/* std::map-style lower-bound search on a tree whose root is this->head->parent; takes a lock guard around it */
GAME_FN(0x5661f0, THISCALL, uint32_t *, Tree_LowerBound_5661f0, (uint8_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *best;
    uint32_t *node;
    uint32_t *nil;

    CALL_THIS(0x5c1e2d, &guard);
    best = FIELD(uint32_t *, self, 4);
    node = (uint32_t *)best[1];
    nil = GAME_VAR(uint32_t *, 0xa53744);
    if (node != nil) {
        do {
            if (*key < node[3]) {
                best = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(0x5c1ec9, &guard);
    return best;
}
