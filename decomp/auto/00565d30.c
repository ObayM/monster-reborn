#include "../decomp.h"

typedef struct RbNode RbNode;
struct RbNode {
    RbNode *left;    /* 0x00 */
    RbNode *parent;  /* 0x04 */
    RbNode *right;   /* 0x08 */
    uint32_t key;    /* 0x0c */
    uint32_t color;  /* 0x10  0 = red, 1 = black */
};
_Static_assert(offsetof(RbNode, parent) == 4 && offsetof(RbNode, right) == 8 && offsetof(RbNode, key) == 0xc && offsetof(RbNode, color) == 0x10, "RbNode");

static void RbRotL_565d30(uint32_t this_, RbNode *x) {
    uint32_t g[2];
    RbNode *head = FIELD(RbNode *, this_, 4);
    RbNode *y;
    CALL(CritSec_Enter, g);
    y = x->right;
    x->right = y->left;
    if (y->left != GAME_VAR(RbNode *, 0xa53744)) y->left->parent = x;
    y->parent = x->parent;
    if (x == head->parent) head->parent = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
    CALL_THIS(AT_sub_5c1ec9, g);
}

static void RbRotR_565d30(uint32_t this_, RbNode *x) {
    uint32_t g[2];
    RbNode *head = FIELD(RbNode *, this_, 4);
    RbNode *y;
    CALL(CritSec_Enter, g);
    y = x->left;
    x->left = y->right;
    if (y->right != GAME_VAR(RbNode *, 0xa53744)) y->right->parent = x;
    y->parent = x->parent;
    if (x == head->parent) head->parent = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
    CALL_THIS(AT_sub_5c1ec9, g);
}

/* red-black tree (std::map) node insert + rebalance; returns out iterator */
GAME_FN(0x565d30, THISCALL, uint32_t *, RbTree_Insert_565d30, (uint32_t this_, uint32_t *out, uint32_t flag, RbNode *parent, uint32_t *key)) {
    uint32_t g0[2];
    RbNode *head;
    RbNode *n;
    RbNode *s;
    CALL(CritSec_Enter, g0);
    n = (RbNode *)CALL(new_54a1d0, 0x14);
    n->parent = parent;
    n->color = 0;
    n->left = GAME_VAR(RbNode *, 0xa53744);
    n->right = GAME_VAR(RbNode *, 0xa53744);
    CALL(sub_4138d0, &n->key, key);
    FIELD(uint32_t, this_, 0xc) = FIELD(uint32_t, this_, 0xc) + 1;
    head = FIELD(RbNode *, this_, 4);
    if (parent == head || flag != GAME_VAR(uint32_t, 0xa53744) || *key < parent->key) {
        parent->left = n;
        head = FIELD(RbNode *, this_, 4);
        if (parent == head) {
            head->parent = n;
            FIELD(RbNode *, this_, 4)->right = n;
        } else if (parent == head->left) {
            head->left = n;
        }
    } else {
        parent->right = n;
        head = FIELD(RbNode *, this_, 4);
        if (parent == head->right) head->right = n;
    }
    s = n;
    while (s != FIELD(RbNode *, this_, 4)->parent) {
        RbNode *p = s->parent;
        RbNode *g, *u;
        if (p->color != 0) break;
        g = p->parent;
        if (p == g->left) {
            u = g->right;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                s->parent->parent->color = 0;
                s = s->parent->parent;
            } else {
                if (s == p->right) {
                    s = p;
                    RbRotL_565d30(this_, s);
                }
                s->parent->color = 1;
                s->parent->parent->color = 0;
                RbRotR_565d30(this_, s->parent->parent);
            }
        } else {
            u = g->left;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                s->parent->parent->color = 0;
                s = s->parent->parent;
            } else {
                if (s == p->left) {
                    s = p;
                    RbRotR_565d30(this_, s);
                }
                s->parent->color = 1;
                s->parent->parent->color = 0;
                RbRotL_565d30(this_, s->parent->parent);
            }
        }
    }
    FIELD(RbNode *, this_, 4)->parent->color = 1;
    *out = (uint32_t)n;
    CALL_THIS(AT_sub_5c1ec9, g0);
    return out;
}
