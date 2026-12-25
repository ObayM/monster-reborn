#include "../pixels.h"

/* a node of the red-black tree behind the sound set, as MSVC6 lays it out */
typedef struct TreeNode {
    struct TreeNode *left;      /* 0x00 */
    struct TreeNode *parent;    /* 0x04  the header's parent is the root */
    struct TreeNode *right;     /* 0x08 */
    uint32_t key;               /* 0x0c */
    uint32_t black;             /* 0x10 */
} TreeNode;

typedef struct SoundSet {
    uint32_t unknown_00;        /* 0x00 */
    TreeNode *header;           /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t count;             /* 0x0c */
} SoundSet;

#define NIL_NODE ((TreeNode *)Sound_SetNil)

static void RotateLeft(SoundSet *self, TreeNode *x)
{
    uint32_t lock[2];
    CALL(CritSec_Enter, lock);
    TreeNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL_NODE) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    TreeNode *header = self->header;
    if (x == header->parent) {
        header->parent = y;
    } else {
        TreeNode *up = x->parent;
        if (x == up->left) {
            up->left = y;
        } else {
            up->right = y;
        }
    }
    y->left = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void RotateRight(SoundSet *self, TreeNode *x)
{
    uint32_t lock[2];
    CALL(CritSec_Enter, lock);
    TreeNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL_NODE) {
        y->right->parent = x;
    }
    y->parent = x->parent;
    TreeNode *header = self->header;
    if (x == header->parent) {
        header->parent = y;
    } else {
        TreeNode *up = x->parent;
        if (x == up->right) {
            up->right = y;
        } else {
            up->left = y;
        }
    }
    y->right = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* std::set insert: hangs a new node for key under parent, rebalances and gives the node back through out. */
GAME_FN(0x55f820, THISCALL, TreeNode **, SoundSet_InsertNode,
        (SoundSet *self, TreeNode **out, uint32_t where, TreeNode *parent, uint32_t *key))
{
    uint32_t lock[2];
    TreeNode *node;
    uint32_t *header;
    CALL(CritSec_Enter, lock);
    node = (TreeNode *)CALL(Mem_Alloc, sizeof(TreeNode));
    node->parent = parent;
    node->black = 0;
    *(uint32_t *)&node->left = Sound_SetNil;
    *(uint32_t *)&node->right = Sound_SetNil;
    CALL(Vector_ConstructDword, &node->key, key);
    self->count++;
    if (parent == (TreeNode *)((uint32_t *)self)[1] || where != Sound_SetNil || *key < parent->key) {
        parent->left = node;
        header = (uint32_t *)((uint32_t *)self)[1];
        if (parent == (TreeNode *)header) {
            header[1] = (uint32_t)node;
            ((uint32_t *)((uint32_t *)self)[1])[2] = (uint32_t)node;
        } else if ((uint32_t)parent == header[0]) {
            header[0] = (uint32_t)node;
        }
    } else {
        parent->right = node;
        header = (uint32_t *)((uint32_t *)self)[1];
        if ((uint32_t)parent == header[2]) header[2] = (uint32_t)node;
    }
    TreeNode *x = node;
    if (x != (self)->header->parent) {
        do {
            TreeNode *up = x->parent;
            if (up->black != 0) {
                break;
            }
            TreeNode *grand = up->parent;
            if (up == grand->left) {
                TreeNode *uncle = grand->right;
                if (uncle->black == 0) {
                    up->black = 1;
                    uncle->black = 1;
                    x->parent->parent->black = 0;
                    x = x->parent->parent;
                } else {
                    if (x == up->right) {
                        x = up;
                        RotateLeft(self, x);
                    }
                    x->parent->black = 1;
                    x->parent->parent->black = 0;
                    RotateRight(self, x->parent->parent);
                }
            } else {
                TreeNode *uncle = grand->left;
                if (uncle->black == 0) {
                    up->black = 1;
                    uncle->black = 1;
                    x->parent->parent->black = 0;
                    x = x->parent->parent;
                } else {
                    if (x == up->left) {
                        x = up;
                        RotateRight(self, x);
                    }
                    x->parent->black = 1;
                    x->parent->parent->black = 0;
                    RotateLeft(self, x->parent->parent);
                }
            }
        } while (x != (self)->header->parent);
    }
    (self)->header->parent->black = 1;
    *out = node;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}
