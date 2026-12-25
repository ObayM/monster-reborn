#include "../decomp.h"

/* a node of the tree the set is built on: left, parent, right */
typedef struct TNode { struct TNode *left, *parent, *right; } TNode;

/* std::map/set iterator increment (_Inc): advance *it to the in-order successor, under the container lock.
 * ObjectSet_Nil is the sentinel node. */
GAME_FN(0x45e000, THISCALL, uint32_t, ObjectSet_NextNode, (uint32_t *it)) {
    uint32_t lock1, lock2;
    CALL(CritSec_Enter, &lock1);
    TNode *nil = (TNode *)ObjectSet_Nil;
    TNode *node = (TNode *)*it;
    if (node->right != nil) {
        /* go to the leftmost node of the right subtree */
        TNode *child = node->right;
        CALL(CritSec_Enter, &lock2);
        TNode *left = child->left;
        nil = (TNode *)ObjectSet_Nil;
        if (left != nil) {
            do {
                child = left;
                left = child->left;
            } while (left != nil);
        }
        CALL_THIS(AT_CritSec_Leave, &lock2);
        *it = (uint32_t)child;
    } else {
        /* climb up while we come from a right child, then step over the parent */
        TNode *p = node->parent;
        if ((TNode *)*it == p->right) {
            do {
                *it = (uint32_t)p;
                p = p->parent;
            } while ((TNode *)*it == p->right);
        }
        if (((TNode *)*it)->right != p) {
            *it = (uint32_t)p;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lock1);
}
