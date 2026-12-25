#include "../decomp.h"

typedef struct TreeNode TreeNode;
struct TreeNode {
    TreeNode *left;   /* 0x00 */
    TreeNode *parent; /* 0x04 */
    TreeNode *right;  /* 0x08 */
};
_Static_assert(offsetof(TreeNode, left) == 0 && offsetof(TreeNode, parent) == 4 && offsetof(TreeNode, right) == 8, "TreeNode");

typedef struct TreeIterator TreeIterator;
struct TreeIterator {
    TreeNode *node; /* 0x00 */
};
_Static_assert(offsetof(TreeIterator, node) == 0, "TreeIterator");

/* advances an RB-tree iterator to its in-order successor */
GAME_FN(0x54ac50, THISCALL, uint32_t, TreeIterator_Next, (TreeIterator *self)) {
    uint32_t lock1, lock2;
    TreeNode *cur, *sentinel, *right;

    CALL(CritSec_Enter, &lock1);

    cur = self->node;
    sentinel = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil));
    right = cur->right;

    if (right != sentinel) {
        TreeNode *p, *n, *sent2;

        CALL(CritSec_Enter, &lock2);
        p = right;
        n = p->left;
        sent2 = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil));
        while (n != sent2) {
            p = n;
            n = p->left;
        }
        CALL_THIS(AT_CritSec_Leave, &lock2);
        self->node = p;
        cur = p;
    } else {
        TreeNode *e;

        e = cur->parent;
        while (cur == e->right) {
            self->node = e;
            cur = e;
            e = e->parent;
        }
        if (cur->right != e) {
            self->node = e;
            cur = e;
        }
    }

    return CALL_THIS(AT_CritSec_Leave, &lock1);
}
