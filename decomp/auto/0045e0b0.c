#include "../pixels.h"

/* std::map/set iterator decrement (_Dec): move *it to the in-order predecessor, under the container lock.
 * The flag at +0x10 marks the head node, whose parent is the root and whose right child is the largest entry. */
GAME_FN(0x45e0b0, THISCALL, uint32_t, ObjectSet_PrevNode, (uint32_t **it)) {
    uint32_t lock;

    CALL(CritSec_Enter, &lock);
    uint32_t *node = *it;
    if (FIELD(uint32_t, node, 0x10) == 0
        && (uint32_t *)FIELD(uint32_t, FIELD(uint32_t, node, 4), 4) == node) {
        /* the head node: step back to the largest entry */
        *it = (uint32_t *)FIELD(uint32_t, node, 8);
    } else {
        uint32_t *left = (uint32_t *)FIELD(uint32_t, node, 0);
        uint32_t *nil = (uint32_t *)ObjectSet_Nil;
        if (left != nil) {
            /* the largest entry of the left subtree */
            uint32_t *max = left;
            CALL(CritSec_Enter, &lock);
            uint32_t *right = (uint32_t *)FIELD(uint32_t, max, 8);
            if (right != (uint32_t *)ObjectSet_Nil) {
                nil = (uint32_t *)ObjectSet_Nil;
                do {
                    max = right;
                    right = (uint32_t *)FIELD(uint32_t, right, 8);
                } while (right != nil);
            }
            CALL_THIS(AT_CritSec_Leave, &lock);
            *it = max;
        } else {
            /* no left child: climb up while the node is a left child itself */
            uint32_t *parent = (uint32_t *)FIELD(uint32_t, node, 4);
            if (node == (uint32_t *)FIELD(uint32_t, parent, 0)) {
                do {
                    *it = parent;
                    parent = (uint32_t *)FIELD(uint32_t, parent, 4);
                } while (*it == (uint32_t *)FIELD(uint32_t, parent, 0));
            }
            *it = parent;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}
