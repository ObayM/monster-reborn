#include "../pixels.h"

typedef struct RBNode RBNode;
struct RBNode {
    RBNode *left;    /* 0x00 */
    RBNode *parent;  /* 0x04 */
    RBNode *right;   /* 0x08 */
    uint32_t key;    /* 0x0c */
    uint32_t value;  /* 0x10 */
    int32_t color;   /* 0x14  0 = red, 1 = black */
};
typedef struct RBTree {
    uint32_t pad0;   /* 0x00 */
    RBNode *head;    /* 0x04  head->parent is the root, head->left the smallest, head->right the largest node */
    uint32_t pad1;   /* 0x08 */
    uint32_t size;   /* 0x0c */
} RBTree;
_Static_assert(offsetof(RBNode, parent) == 4 && offsetof(RBNode, right) == 8 &&
               offsetof(RBNode, key) == 0xc && offsetof(RBNode, color) == 0x14, "RBNode");
_Static_assert(offsetof(RBTree, head) == 4 && offsetof(RBTree, size) == 0xc, "RBTree");

static void rb_rotl(RBTree *t, RBNode *p) {
    uint32_t lock[2];
    RBNode *nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    RBNode *child;
    CALL(CritSec_Enter, lock);
    child = p->right;
    p->right = child->left;
    if (child->left != nil) child->left->parent = p;
    child->parent = p->parent;
    if (p == t->head->parent) t->head->parent = child;
    else if (p == p->parent->left) p->parent->left = child;
    else p->parent->right = child;
    child->left = p;
    p->parent = child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void rb_rotr(RBTree *t, RBNode *p) {
    uint32_t lock[2];
    RBNode *nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    RBNode *child;
    CALL(CritSec_Enter, lock);
    child = p->left;
    p->left = child->right;
    if (child->right != nil) child->right->parent = p;
    child->parent = p->parent;
    if (p == t->head->parent) t->head->parent = child;
    else if (p == p->parent->right) p->parent->right = child;
    else p->parent->left = child;
    child->right = p;
    p->parent = child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* red-black tree node insert (std::map/set _Insert) with rebalancing */
GAME_FN(0x496050, THISCALL, RBNode **, ComMap_InsertNode, (RBTree *t, RBNode **out, int32_t where, RBNode *y, uint32_t *val)) {
    uint32_t lock[2];
    RBNode *nil;
    RBNode *x;
    RBNode *s;
    CALL(CritSec_Enter, lock);
    x = (RBNode *)CALL(Mem_Alloc, 0x18);
    x->parent = y;
    x->color = 0;
    x->left = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    x->right = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    CALL(ComMap_CopyPair, &x->key, val);
    t->size = t->size + 1;
    nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    if (y == t->head || where != (int32_t)(uintptr_t)nil || *val < y->key) {
        y->left = x;
        if (y == t->head) {
            t->head->parent = x;
            t->head->right = x;
        } else if (y == t->head->left) {
            t->head->left = x;
        }
    } else {
        y->right = x;
        if (y == t->head->right) t->head->right = x;
    }
    s = x;
    if (s != t->head->parent) {
        do {
            RBNode *parent = s->parent;
            RBNode *grandparent;
            RBNode *uncle;
            if (parent->color != 0) break;
            grandparent = parent->parent;
            if (parent == grandparent->left) {
                uncle = grandparent->right;
                if (uncle->color == 0) {
                    parent->color = 1;
                    uncle->color = 1;
                    s->parent->parent->color = 0;
                    s = s->parent->parent;
                } else {
                    if (s == parent->right) {
                        s = parent;
                        rb_rotl(t, s);
                    }
                    s->parent->color = 1;
                    s->parent->parent->color = 0;
                    rb_rotr(t, s->parent->parent);
                }
            } else {
                uncle = grandparent->left;
                if (uncle->color == 0) {
                    parent->color = 1;
                    uncle->color = 1;
                    s->parent->parent->color = 0;
                    s = s->parent->parent;
                } else {
                    if (s == parent->left) {
                        s = parent;
                        rb_rotr(t, s);
                    }
                    s->parent->color = 1;
                    s->parent->parent->color = 0;
                    rb_rotl(t, s->parent->parent);
                }
            }
        } while (s != t->head->parent);
    }
    t->head->parent->color = 1;
    *out = x;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}
