#include "../decomp.h"

/* std::map iterator ++: step to the in-order successor tree node. A node is {left, parent, right};
 * the nil sentinel is ComMap_Nil, and the iterator holds the guard while it touches the tree */
GAME_FN(0x496460, THISCALL, uint32_t, ComMap_NextNode, (uint32_t *self)) {
    uint32_t guardA, guardB;
    uint32_t node, parent, right, left;

    CALL(CritSec_Enter, &guardB);
    node = *self;
    right = FIELD(uint32_t, node, 8);
    if (right == ComMap_Nil) {
        parent = FIELD(uint32_t, node, 4);
        if (node == FIELD(uint32_t, parent, 8)) {
            do {
                node = parent;
                *self = parent;
                parent = FIELD(uint32_t, parent, 4);
            } while (node == FIELD(uint32_t, parent, 8));
        }
        if (FIELD(uint32_t, node, 8) != parent)
            *self = parent;
    } else {
        CALL(CritSec_Enter, &guardA);
        left = *(uint32_t *)right;
        if (left != ComMap_Nil) {
            do {
                right = left;
                left = *(uint32_t *)left;
            } while (left != ComMap_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &guardA);
        *self = right;
    }
    return CALL_THIS(AT_CritSec_Leave, &guardB);
}
