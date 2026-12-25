#include "../decomp.h"

/* std::map iterator ++: step to the in-order successor tree node. A node is {left, parent, right};
 * the nil sentinel is ComMap_Nil, and the iterator holds the guard while it touches the tree */
struct MapNode {
    uint32_t left;      /* 0x00 */
    uint32_t parent;    /* 0x04 */
    uint32_t right;     /* 0x08 */
};

GAME_FN(0x496460, THISCALL, uint32_t, ComMap_NextNode, (uint32_t *self)) {
    uint32_t guardA, guardB;
    struct MapNode *node, *parent, *right, *left;

    CALL(CritSec_Enter, &guardB);
    node = (struct MapNode *)*self;
    if (node->right == ComMap_Nil) {
        parent = (struct MapNode *)node->parent;
        if (node == (struct MapNode *)parent->right) {
            do {
                node = parent;
                *self = (uint32_t)parent;
                parent = (struct MapNode *)parent->parent;
            } while (node == (struct MapNode *)parent->right);
        }
        if (node->right != (uint32_t)parent)
            *self = (uint32_t)parent;
    } else {
        right = (struct MapNode *)node->right;
        CALL(CritSec_Enter, &guardA);
        left = (struct MapNode *)right->left;
        if (left != (struct MapNode *)ComMap_Nil) {
            do {
                right = left;
                left = (struct MapNode *)left->left;
            } while (left != (struct MapNode *)ComMap_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &guardA);
        *self = (uint32_t)right;
    }
    return CALL_THIS(AT_CritSec_Leave, &guardB);
}
