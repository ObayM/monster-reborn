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

static TreeNode *Tree_GetNil_4acc60(void) {
    return (TreeNode *)(uint32_t)Surface_RegistryNil;
}

/* inserts a node into a red-black tree using an insertion hint and rebalances */
GAME_FN(0x4acc60, THISCALL, TreeNode **, SurfaceSet_InsertNode,
        (TreeObj *self, TreeNode **out, uint32_t arg2, uint32_t arg3, uint32_t *arg4)) {
    uint32_t lock_outer = 0;
    uint32_t lock_a = arg3;
    uint32_t lock_b = (uint32_t)arg4;
    uint32_t lock_c = arg2;
    uint32_t lock_d = 0;
    TreeNode *new_node;
    TreeNode *head;
    TreeNode *cur;
    TreeNode *hint = (TreeNode *)(uint32_t)arg3;
    uint32_t cnt;

    CALL(CritSec_Enter, &lock_outer);

    new_node = (TreeNode *)CALL(Mem_Alloc, 0x14);
    new_node->parent = hint;
    new_node->color = 0;
    new_node->left = Tree_GetNil_4acc60();
    new_node->right = Tree_GetNil_4acc60();
    CALL(Vector_ConstructDword, &new_node->value, arg4);

    cnt = self->count;
    head = self->head;
    self->count = cnt + 1;

    if (hint == head || arg2 != (uint32_t)Tree_GetNil_4acc60() ||
        *arg4 < hint->value) {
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

    cur = new_node;
    if (cur != head->parent) {
        do {
            TreeNode *parent = cur->parent;
            if (parent->color != 0) break;

            TreeNode *grand = parent->parent;
            if (parent == grand->left) {
                TreeNode *uncle = grand->right;
                if (uncle->color != 0) {
                    if (cur == parent->right) {
                        CALL(CritSec_Enter, &lock_a);
                        cur = parent;
                        TreeNode *y = cur->right;
                        TreeNode *child = y->left;
                        cur->right = child;
                        if (child != Tree_GetNil_4acc60())
                            child->parent = cur;
                        y->parent = cur->parent;
                        if (cur == head->parent) {
                            head->parent = y;
                        } else {
                            TreeNode *gp = cur->parent;
                            if (cur == gp->left) gp->left = y;
                            else gp->right = y;
                        }
                        y->left = cur;
                        cur->parent = y;
                        CALL_THIS(AT_CritSec_Leave, &lock_a);
                    }

                    parent = cur->parent;
                    parent->color = 1;
                    grand = parent->parent;
                    grand->color = 0;

                    TreeNode *g = grand;
                    CALL(CritSec_Enter, &lock_b);
                    TreeNode *y = g->left;
                    TreeNode *child = y->right;
                    g->left = child;
                    if (child != Tree_GetNil_4acc60())
                        child->parent = g;
                    y->parent = g->parent;
                    if (g == head->parent) {
                        head->parent = y;
                        y->right = g;
                        g->parent = y;
                    } else {
                        TreeNode *gp = g->parent;
                        if (g == gp->right) {
                            gp->right = y;
                            y->right = g;
                            g->parent = y;
                        } else {
                            gp->left = y;
                            y->right = g;
                            g->parent = y;
                        }
                    }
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
                        CALL(CritSec_Enter, &lock_c);
                        cur = parent;
                        TreeNode *y = cur->left;
                        TreeNode *child = y->right;
                        cur->left = child;
                        if (child != Tree_GetNil_4acc60())
                            child->parent = cur;
                        y->parent = cur->parent;
                        if (cur == head->parent) {
                            head->parent = y;
                        } else {
                            TreeNode *gp = cur->parent;
                            if (cur == gp->right) gp->right = y;
                            else gp->left = y;
                        }
                        y->right = cur;
                        cur->parent = y;
                        CALL_THIS(AT_CritSec_Leave, &lock_c);
                    }

                    parent = cur->parent;
                    parent->color = 1;
                    grand = parent->parent;
                    grand->color = 0;

                    TreeNode *g = grand;
                    CALL(CritSec_Enter, &lock_d);
                    TreeNode *y = g->right;
                    TreeNode *child = y->left;
                    g->right = child;
                    if (child != Tree_GetNil_4acc60())
                        child->parent = g;
                    y->parent = g->parent;
                    if (g == head->parent) {
                        head->parent = y;
                    } else {
                        TreeNode *gp = g->parent;
                        if (g == gp->left) gp->left = y;
                        else gp->right = y;
                    }
                    y->left = g;
                    g->parent = y;
                    CALL_THIS(AT_CritSec_Leave, &lock_d);
                } else {
                    parent->color = 1;
                    uncle->color = 1;
                    grand->color = 0;
                    cur = grand;
                }
            }
        } while (cur != head->parent);
    }

    head->parent->color = 1;
    *out = new_node;
    CALL_THIS(AT_CritSec_Leave, &lock_outer);
    return out;
}
