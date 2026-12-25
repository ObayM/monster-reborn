#include "../decomp.h"

/* the head's parent is the root, its left and right the smallest and biggest node */
typedef struct RbNode RbNode;
struct RbNode {
    RbNode *left;               /* 0x00 */
    RbNode *parent;             /* 0x04 */
    RbNode *right;              /* 0x08 */
    uint32_t key;               /* 0x0c */
    uint32_t color;             /* 0x10  0 red, 1 black */
};

typedef struct TimerSet {
    uint32_t unknown_00;
    RbNode *head;               /* 0x04 */
    uint32_t unknown_08;
    uint32_t count;             /* 0x0c */
} TimerSet;

#define NIL GAME_VAR(RbNode *, ADDR(TimerSet_Nil))

/* rotate x to the left, lifting its right child */
static void rotate_left(TimerSet *set, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = set->head;
    CALL(CritSec_Enter, guard);
    RbNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL)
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
static void rotate_right(TimerSet *set, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = set->head;
    CALL(CritSec_Enter, guard);
    RbNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL)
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
GAME_FN(0x565d30, THISCALL, uint32_t *, TimerSet_InsertNode,
        (uint32_t this_, uint32_t *out, uint32_t flag, RbNode *parent, uint32_t *key)) {
    TimerSet *set = (TimerSet *)this_;
    uint32_t guard[2];
    CALL(CritSec_Enter, guard);

    RbNode *node = (RbNode *)CALL(Mem_Alloc, sizeof(RbNode));
    node->parent = parent;
    node->color = 0;
    node->left = NIL;
    node->right = NIL;
    CALL(Vector_ConstructDword, &node->key, key);
    set->count++;

    RbNode *head = set->head;
    if (parent == head || flag != TimerSet_Nil || *key < parent->key) {
        parent->left = node;
        head = set->head;
        if (parent == head) {
            head->parent = node;
            set->head->right = node;
        } else if (parent == head->left) {
            head->left = node;
        }
    } else {
        parent->right = node;
        head = set->head;
        if (parent == head->right)
            head->right = node;
    }

    RbNode *x = node;
    while (x != set->head->parent) {
        RbNode *p = x->parent;
        if (p->color != 0)
            break;
        RbNode *grandparent = p->parent;
        if (p == grandparent->left) {
            RbNode *uncle = grandparent->right;
            if (uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->right) {
                    x = p;
                    rotate_left(set, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rotate_right(set, x->parent->parent);
            }
        } else {
            RbNode *uncle = grandparent->left;
            if (uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->left) {
                    x = p;
                    rotate_right(set, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rotate_left(set, x->parent->parent);
            }
        }
    }
    set->head->parent->color = 1;

    *out = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, guard);
    return out;
}
