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
    uint32_t outer_token, inner_token;

    CALL(CritSec_Enter, &outer_token);

    TreeNode *cur = self->node;
    TreeNode *sentinel = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil));
    TreeNode *right = cur->right;

    if (right != sentinel) {
        CALL(CritSec_Enter, &inner_token);
        TreeNode *successor = right;
        TreeNode *next = successor->left;
        sentinel = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil)); /* read again, the lock call may have changed it */
        while (next != sentinel) {
            successor = next;
            next = successor->left;
        }
        CALL_THIS(AT_CritSec_Leave, &inner_token);
        self->node = successor;
        cur = successor;
    } else {
        TreeNode *up = cur->parent;
        while (cur == up->right) {
            self->node = up;
            cur = up;
            up = up->parent;
        }
        if (cur->right != up) {
            self->node = up;
            cur = up;
        }
    }

    return CALL_THIS(AT_CritSec_Leave, &outer_token);
}
