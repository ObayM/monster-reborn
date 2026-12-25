#include "../decomp.h"

typedef struct TreeNode TreeNode;
typedef struct TreeObj TreeObj;

struct TreeNode {
    TreeNode *left;   /* 0x00 */
    TreeNode *parent; /* 0x04 */
    TreeNode *right;  /* 0x08 */
    uint32_t value;   /* 0x0c */
    uint32_t color;   /* 0x10 */
};
_Static_assert(offsetof(TreeNode, left) == 0x00 && offsetof(TreeNode, parent) == 0x04 &&
               offsetof(TreeNode, right) == 0x08 && offsetof(TreeNode, value) == 0x0c &&
               offsetof(TreeNode, color) == 0x10, "TreeNode");

struct TreeObj {
    uint32_t field0;  /* 0x00 */
    TreeNode *head;   /* 0x04 */
    uint32_t field8;  /* 0x08 */
    uint32_t count;   /* 0x0c */
};
_Static_assert(offsetof(TreeObj, head) == 0x04 && offsetof(TreeObj, count) == 0x0c, "TreeObj");

static TreeNode *Tree_Nil(void) {
    return (TreeNode *)(uint32_t)Surface_RegistryNil;
}

/* inserts a node into a red-black tree using an insertion hint and rebalances */
GAME_FN(0x4acc60, THISCALL, TreeNode **, SurfaceSet_InsertNode,
        (TreeObj *tree, TreeNode **out, TreeNode *pos, TreeNode *hint, uint32_t *value)) {
    uint32_t lock_outer = 0;
    uint32_t lock_a = (uint32_t)hint;
    uint32_t lock_b = (uint32_t)value;
    uint32_t lock_c = (uint32_t)pos;
    uint32_t lock_d = 0;

    CALL(CritSec_Enter, &lock_outer);

    TreeNode *new_node = (TreeNode *)CALL(Mem_Alloc, 0x14);
    new_node->parent = hint;
    new_node->color = 0;
    new_node->left = Tree_Nil();
    new_node->right = Tree_Nil();
    CALL(Vector_ConstructDword, &new_node->value, value);

    uint32_t old_count = tree->count;
    TreeNode *head = tree->head;
    tree->count = old_count + 1;

    if (hint == head || pos != Tree_Nil() || *value < hint->value) {
        hint->left = new_node;
        if (hint == head) {
            head->parent = new_node;
            head->right = new_node;
        } else if (hint == head->left) {
            head->left = new_node;
        }
    } else {
        hint->right = new_node;
        if (hint == head->right) {
            head->right = new_node;
        }
    }

    TreeNode *cur = new_node;
    while (cur != head->parent) {
        TreeNode *parent = cur->parent;
        if (parent->color != 0) break;

        TreeNode *grand = parent->parent;
        if (parent == grand->left) {
            TreeNode *uncle = grand->right;
            if (uncle->color != 0) {
                if (cur == parent->right) {
                    /* left rotation around the parent */
                    CALL(CritSec_Enter, &lock_a);
                    cur = parent;
                    TreeNode *pivot = cur->right;
                    TreeNode *middle = pivot->left;
                    cur->right = middle;
                    if (middle != Tree_Nil()) middle->parent = cur;
                    pivot->parent = cur->parent;
                    if (cur == head->parent) {
                        head->parent = pivot;
                    } else {
                        TreeNode *upper = cur->parent;
                        if (cur == upper->left) upper->left = pivot;
                        else upper->right = pivot;
                    }
                    pivot->left = cur;
                    cur->parent = pivot;
                    CALL_THIS(AT_CritSec_Leave, &lock_a);
                }

                parent = cur->parent;
                parent->color = 1;
                grand = parent->parent;
                grand->color = 0;

                /* right rotation around the grandparent */
                CALL(CritSec_Enter, &lock_b);
                TreeNode *g = grand;
                TreeNode *pivot = g->left;
                TreeNode *middle = pivot->right;
                g->left = middle;
                if (middle != Tree_Nil()) middle->parent = g;
                pivot->parent = g->parent;
                if (g == head->parent) {
                    head->parent = pivot;
                } else {
                    TreeNode *gp = g->parent;
                    if (g == gp->right) gp->right = pivot;
                    else gp->left = pivot;
                }
                pivot->right = g;
                g->parent = pivot;
                CALL_THIS(AT_CritSec_Leave, &lock_b);
            } else {
                parent->color = 1;
                uncle->color = 1;
                grand->color = 0;
                cur = grand;
            }
        } else {
            TreeNode *uncle = grand->left;
            if (uncle->color != 0) {
                if (cur == parent->left) {
                    /* right rotation around the parent */
                    CALL(CritSec_Enter, &lock_c);
                    cur = parent;
                    TreeNode *pivot = cur->left;
                    TreeNode *middle = pivot->right;
                    cur->left = middle;
                    if (middle != Tree_Nil()) middle->parent = cur;
                    pivot->parent = cur->parent;
                    if (cur == head->parent) {
                        head->parent = pivot;
                    } else {
                        TreeNode *upper = cur->parent;
                        if (cur == upper->right) upper->right = pivot;
                        else upper->left = pivot;
                    }
                    pivot->right = cur;
                    cur->parent = pivot;
                    CALL_THIS(AT_CritSec_Leave, &lock_c);
                }

                parent = cur->parent;
                parent->color = 1;
                grand = parent->parent;
                grand->color = 0;

                /* left rotation around the grandparent */
                CALL(CritSec_Enter, &lock_d);
                TreeNode *g = grand;
                TreeNode *pivot = g->right;
                TreeNode *middle = pivot->left;
                g->right = middle;
                if (middle != Tree_Nil()) middle->parent = g;
                pivot->parent = g->parent;
                if (g == head->parent) {
                    head->parent = pivot;
                } else {
                    TreeNode *gp = g->parent;
                    if (g == gp->left) gp->left = pivot;
                    else gp->right = pivot;
                }
                pivot->left = g;
                g->parent = pivot;
                CALL_THIS(AT_CritSec_Leave, &lock_d);
            } else {
                parent->color = 1;
                uncle->color = 1;
                grand->color = 0;
                cur = grand;
            }
        }
    }

    head->parent->color = 1;
    *out = new_node;
    CALL_THIS(AT_CritSec_Leave, &lock_outer);
    return out;
}
