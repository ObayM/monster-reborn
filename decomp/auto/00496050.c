#include "../decomp.h"

typedef struct RBNode RBNode;
struct RBNode {
    RBNode *left;    /* 0x00 */
    RBNode *parent;  /* 0x04 */
    RBNode *right;   /* 0x08 */
    uint32_t v0;     /* 0x0c */
    uint32_t v1;     /* 0x10 */
    int32_t color;   /* 0x14  0 = red, 1 = black */
};
typedef struct RBTree {
    uint32_t pad0;   /* 0x00 */
    RBNode *head;    /* 0x04 */
    uint32_t pad1;   /* 0x08 */
    uint32_t size;   /* 0x0c */
} RBTree;
_Static_assert(offsetof(RBNode, parent) == 4 && offsetof(RBNode, right) == 8 && offsetof(RBNode, v0) == 0xc && offsetof(RBNode, color) == 0x14, "RBNode");
_Static_assert(offsetof(RBTree, head) == 4 && offsetof(RBTree, size) == 0xc, "RBTree");

static void rb_rotl_496050(RBTree *t, RBNode *p) {
    uint32_t g[2];
    RBNode *nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    RBNode *r;
    CALL(CritSec_Enter, g);
    r = p->right;
    p->right = r->left;
    if (r->left != nil) r->left->parent = p;
    r->parent = p->parent;
    if (p == t->head->parent) t->head->parent = r;
    else if (p == p->parent->left) p->parent->left = r;
    else p->parent->right = r;
    r->left = p;
    p->parent = r;
    CALL_THIS(AT_CritSec_Leave, g);
}

static void rb_rotr_496050(RBTree *t, RBNode *p) {
    uint32_t g[2];
    RBNode *nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    RBNode *l;
    CALL(CritSec_Enter, g);
    l = p->left;
    p->left = l->right;
    if (l->right != nil) l->right->parent = p;
    l->parent = p->parent;
    if (p == t->head->parent) t->head->parent = l;
    else if (p == p->parent->right) p->parent->right = l;
    else p->parent->left = l;
    l->right = p;
    p->parent = l;
    CALL_THIS(AT_CritSec_Leave, g);
}

/* red-black tree node insert (std::map/set _Insert) with rebalancing */
GAME_FN(0x496050, THISCALL, RBNode **, ComMap_InsertNode, (RBTree *t, RBNode **out, int32_t wh, RBNode *y, uint32_t *val)) {
    uint32_t fg[2];
    RBNode *nil;
    RBNode *x;
    RBNode *s;
    CALL(CritSec_Enter, fg);
    x = (RBNode *)CALL(Mem_Alloc, 0x18);
    x->parent = y;
    x->color = 0;
    x->left = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    x->right = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    CALL(ComMap_CopyPair, &x->v0, val);
    t->size = t->size + 1;
    nil = GAME_VAR(RBNode *, ADDR(ComMap_Nil));
    if (y == t->head || wh != (int32_t)(uintptr_t)nil || *val < y->v0) {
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
            RBNode *p = s->parent;
            RBNode *gp;
            RBNode *u;
            if (p->color != 0) break;
            gp = p->parent;
            if (p == gp->left) {
                u = gp->right;
                if (u->color == 0) {
                    p->color = 1;
                    u->color = 1;
                    s->parent->parent->color = 0;
                    s = s->parent->parent;
                } else {
                    if (s == p->right) {
                        s = p;
                        rb_rotl_496050(t, s);
                    }
                    s->parent->color = 1;
                    s->parent->parent->color = 0;
                    rb_rotr_496050(t, s->parent->parent);
                }
            } else {
                u = gp->left;
                if (u->color == 0) {
                    p->color = 1;
                    u->color = 1;
                    s->parent->parent->color = 0;
                    s = s->parent->parent;
                } else {
                    if (s == p->left) {
                        s = p;
                        rb_rotr_496050(t, s);
                    }
                    s->parent->color = 1;
                    s->parent->parent->color = 0;
                    rb_rotl_496050(t, s->parent->parent);
                }
            }
        } while (s != t->head->parent);
    }
    t->head->parent->color = 1;
    *out = x;
    CALL_THIS(AT_CritSec_Leave, fg);
    return out;
}
