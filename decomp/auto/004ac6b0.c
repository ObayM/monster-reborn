#include "../decomp.h"

typedef struct MNode MNode;
struct MNode {
    MNode *left;   /* 0x00 */
    MNode *parent; /* 0x04 */
    MNode *right;  /* 0x08 */
    int val;       /* 0x0c */
    int color;     /* 0x10  0 = red, 1 = black */
};
_Static_assert(offsetof(MNode, left) == 0 && offsetof(MNode, parent) == 4 && offsetof(MNode, right) == 8 && offsetof(MNode, color) == 0x10, "MNode");

#define MNIL (GAME_VAR(MNode *, ADDR(Surface_RegistryNil)))

static void MRotL_4ac6b0(MNode *head, MNode *p) {
    uint32_t lk;
    MNode *r;
    CALL(CritSec_Enter, &lk);
    r = p->right;
    p->right = r->left;
    if (r->left != MNIL) r->left->parent = p;
    r->parent = p->parent;
    if (p == head->parent) head->parent = r;
    else if (p == p->parent->left) p->parent->left = r;
    else p->parent->right = r;
    r->left = p;
    p->parent = r;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

static void MRotR_4ac6b0(MNode *head, MNode *p) {
    uint32_t lk;
    MNode *r;
    CALL(CritSec_Enter, &lk);
    r = p->left;
    p->left = r->right;
    if (r->right != MNIL) r->right->parent = p;
    r->parent = p->parent;
    if (p == head->parent) head->parent = r;
    else if (p == p->parent->right) p->parent->right = r;
    else p->parent->left = r;
    r->right = p;
    p->parent = r;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* std::map (red-black tree) erase(iterator): returns the iterator after the erased node via out */
GAME_FN(0x4ac6b0, THISCALL, uint32_t *, SurfaceSet_Erase, (uint8_t *self, uint32_t *out, MNode *it)) {
    MNode *z = it;
    MNode *iter = it;
    MNode *y, *x, *s, *w, *head;
    uint32_t lk0, lk1;

    CALL(SurfaceSet_IterNext, &iter);
    CALL(CritSec_Enter, &lk0);

    y = z;
    x = z->left;
    if (x == MNIL) {
        x = z->right;
    } else {
        s = z->right;
        if (s != MNIL) {
            CALL(CritSec_Enter, &lk1);
            while (s->left != MNIL) s = s->left;
            CALL_THIS(AT_CritSec_Leave, &lk1);
            x = s->right;
            y = s;
            if (y != z) {
                head = FIELD(MNode *, self, 4);
                z->left->parent = y;
                y->left = z->left;
                if (y == z->right) {
                    x->parent = y;
                } else {
                    x->parent = y->parent;
                    y->parent->left = x;
                    y->right = z->right;
                    z->right->parent = y;
                }
                if (head->parent == z) head->parent = y;
                else if (z->parent->left == z) z->parent->left = y;
                else z->parent->right = y;
                y->parent = z->parent;
                {
                    int c = y->color;
                    y->color = z->color;
                    z->color = c;
                }
                y = z;
                goto fixup;
            }
        }
    }

    x->parent = y->parent;
    head = FIELD(MNode *, self, 4);
    if (head->parent == z) {
        head->parent = x;
    } else if (z->parent->left == z) {
        z->parent->left = x;
    } else {
        z->parent->right = x;
    }
    head = FIELD(MNode *, self, 4);
    if (head->left == z) {
        if (z->right == MNIL) {
            head->left = z->parent;
        } else {
            CALL(CritSec_Enter, &lk1);
            s = x;
            while (s->left != MNIL) s = s->left;
            CALL_THIS(AT_CritSec_Leave, &lk1);
            FIELD(MNode *, self, 4)->left = s;
        }
    }
    head = FIELD(MNode *, self, 4);
    if (head->right == z) {
        if (z->left == MNIL) {
            head->right = z->parent;
        } else {
            CALL(CritSec_Enter, &lk1);
            s = x;
            while (s->right != MNIL) s = s->right;
            CALL_THIS(AT_CritSec_Leave, &lk1);
            FIELD(MNode *, self, 4)->right = s;
        }
    }

fixup:
    head = FIELD(MNode *, self, 4);
    if (y->color == 1) {
        while (x != head->parent && x->color == 1) {
            MNode *p = x->parent;
            if (x == p->left) {
                w = p->right;
                if (w->color == 0) {
                    w->color = 1;
                    x->parent->color = 0;
                    MRotL_4ac6b0(head, x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == 1 && w->right->color == 1) {
                    w->color = 0;
                } else {
                    if (w->right->color == 1) {
                        w->left->color = 1;
                        w->color = 0;
                        MRotR_4ac6b0(head, w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = 1;
                    w->right->color = 1;
                    MRotL_4ac6b0(head, x->parent);
                    break;
                }
            } else {
                w = p->left;
                if (w->color == 0) {
                    w->color = 1;
                    x->parent->color = 0;
                    MRotR_4ac6b0(head, x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == 1 && w->left->color == 1) {
                    w->color = 0;
                } else {
                    if (w->left->color == 1) {
                        w->right->color = 1;
                        w->color = 0;
                        MRotL_4ac6b0(head, w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = 1;
                    w->left->color = 1;
                    MRotR_4ac6b0(head, x->parent);
                    break;
                }
            }
            x = x->parent;
        }
        x->color = 1;
    }

    CALL(Mem_Free, z);
    FIELD(int, self, 0xc) = FIELD(int, self, 0xc) - 1;
    *out = (uint32_t)iter;
    CALL_THIS(AT_CritSec_Leave, &lk0);
    return out;
}
