#include "../decomp.h"

typedef struct RbNode RbNode;
struct RbNode {
    RbNode *left;    /* 0x00 */
    RbNode *parent;  /* 0x04 */
    RbNode *right;   /* 0x08 */
    uint32_t key;    /* 0x0c */
    uint32_t color;  /* 0x10  0 = red, 1 = black */
};
_Static_assert(offsetof(RbNode, parent) == 4 && offsetof(RbNode, right) == 8
    && offsetof(RbNode, key) == 0xc && offsetof(RbNode, color) == 0x10, "RbNode");

/* rotate x to the left, lifting its right child */
static void RbRotateLeft(uint32_t this_, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = FIELD(RbNode *, this_, 4);
    RbNode *y;
    CALL(CritSec_Enter, guard);
    y = x->right;
    x->right = y->left;
    if (y->left != GAME_VAR(RbNode *, ADDR(TimerSet_Nil)))
        y->left->parent = x;
    y->parent = x->parent;
    if (x == head->parent)
        head->parent = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, guard);
}

/* rotate x to the right, lifting its left child */
static void RbRotateRight(uint32_t this_, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = FIELD(RbNode *, this_, 4);
    RbNode *y;
    CALL(CritSec_Enter, guard);
    y = x->left;
    x->left = y->right;
    if (y->right != GAME_VAR(RbNode *, ADDR(TimerSet_Nil)))
        y->right->parent = x;
    y->parent = x->parent;
    if (x == head->parent)
        head->parent = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, guard);
}

/* links a new red node under parent and rebalances the tree */
GAME_FN(0x565d30, THISCALL, uint32_t *, TimerSet_InsertNode, (uint32_t this_, uint32_t *out, uint32_t flag, RbNode *parent, uint32_t *key)) {
    uint32_t guard[2];
    RbNode *head;
    RbNode *node;
    RbNode *x;
    CALL(CritSec_Enter, guard);
    node = (RbNode *)CALL(Mem_Alloc, 0x14);
    node->parent = parent;
    node->color = 0;
    node->left = GAME_VAR(RbNode *, ADDR(TimerSet_Nil));
    node->right = GAME_VAR(RbNode *, ADDR(TimerSet_Nil));
    CALL(Vector_ConstructDword, &node->key, key);
    FIELD(uint32_t, this_, 0xc) = FIELD(uint32_t, this_, 0xc) + 1;
    head = FIELD(RbNode *, this_, 4);
    if (parent == head || flag != TimerSet_Nil || *key < parent->key) {
        parent->left = node;
        head = FIELD(RbNode *, this_, 4);
        if (parent == head) {
            head->parent = node;
            FIELD(RbNode *, this_, 4)->right = node;
        } else if (parent == head->left) {
            head->left = node;
        }
    } else {
        parent->right = node;
        head = FIELD(RbNode *, this_, 4);
        if (parent == head->right)
            head->right = node;
    }
    x = node;
    while (x != FIELD(RbNode *, this_, 4)->parent) {
        RbNode *p = x->parent;
        RbNode *g, *u;
        if (p->color != 0)
            break;
        g = p->parent;
        if (p == g->left) {
            u = g->right;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->right) {
                    x = p;
                    RbRotateLeft(this_, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                RbRotateRight(this_, x->parent->parent);
            }
        } else {
            u = g->left;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->left) {
                    x = p;
                    RbRotateRight(this_, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                RbRotateLeft(this_, x->parent->parent);
            }
        }
    }
    FIELD(RbNode *, this_, 4)->parent->color = 1;
    *out = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, guard);
    return out;
}
