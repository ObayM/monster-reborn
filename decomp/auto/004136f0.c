#include "../decomp.h"

/* std::map-style iterator decrement (--it) on a node pointer stored at *self.
 * Node layout is left, parent, right; DwordMap_Nil is the shared nil sentinel. */
GAME_FN(0x4136f0, THISCALL, uint32_t, DwordMap_Prev, (uint32_t *self)) {
    uint32_t lockA[2];
    uint32_t lockB[2];
    uint32_t *node;

    CALL(CritSec_Enter, &lockA[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else {
        uint32_t left = node[0];
        if (left == DwordMap_Nil) {
            /* no left child: climb up while this node is its parent's left child */
            uint32_t *parent = (uint32_t *)node[1];
            if (*self == parent[0]) {
                do {
                    *self = (uint32_t)parent;
                    parent = (uint32_t *)parent[1];
                } while (*self == parent[0]);
            }
            *self = (uint32_t)parent;
        } else {
            /* left child exists: take its rightmost descendant */
            uint32_t *child = (uint32_t *)left;
            uint32_t *down;
            CALL(CritSec_Enter, &lockB[0]);
            down = (uint32_t *)child[2];
            if (down != (uint32_t *)DwordMap_Nil) {
                do {
                    child = down;
                    down = (uint32_t *)down[2];
                } while (down != (uint32_t *)DwordMap_Nil);
            }
            CALL_THIS(AT_CritSec_Leave, &lockB[0]);
            *self = (uint32_t)child;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lockA[0]);
}
