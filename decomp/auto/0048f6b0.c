#include "../decomp.h"

typedef struct Node Node;
typedef struct Tree Tree;

struct Node {
    Node *left;            /* 0x00 */
    Node *parent;          /* 0x04 */
    Node *right;           /* 0x08 */
    uint8_t value[0x10];   /* 0x0c */
    uint32_t color;        /* 0x1c */
};
_Static_assert(offsetof(Node, left) == 0x00 && offsetof(Node, parent) == 0x04 &&
               offsetof(Node, right) == 0x08 && offsetof(Node, value) == 0x0c &&
               offsetof(Node, color) == 0x1c && sizeof(Node) == 0x20, "Node");

struct Tree {
    uint8_t pad0[4];       /* 0x00 */
    Node *header;          /* 0x04 */
    uint8_t pad1[4];       /* 0x08 */
    uint32_t count;        /* 0x0c */
};
_Static_assert(offsetof(Tree, header) == 0x04 && offsetof(Tree, count) == 0x0c, "Tree");

static Node *Tree_GetNil_48f6b0(void) {
    return (Node *)(uintptr_t)PluginSet_Nil;
}

/* Inserts a new node into a red-black tree and rebalances it. */
GAME_FN(0x48f6b0, THISCALL, void *, PluginSet_InsertNode,
        (Tree *self, Node **out, Node *arg2, Node *arg3, void *arg4)) {
    uint32_t lock0;
    uint32_t lock30;
    uint32_t lock34;
    uint32_t lock2c;
    uint32_t lock10;

    CALL(CritSec_Enter, &lock0);

    Node *node = (Node *)(uintptr_t)CALL(Mem_Alloc, 0x20);
    node->parent = arg3;
    node->color = 0;
    node->left = Tree_GetNil_48f6b0();
    node->right = Tree_GetNil_48f6b0();
    CALL(SharedRef_CopyModule, (void *)&node->value, arg4);

    self->count = self->count + 1;

    Node *header = self->header;
    if (arg3 != header && arg2 == Tree_GetNil_48f6b0()) {
        if ((uint8_t)CALL(Module_IsPathBefore, arg4, (void *)&arg3->value) == 0) {
            arg3->right = node;
            header = self->header;
            if (arg3 == header->right) {
                header->right = node;
            }
            goto inserted;
        }
    }

    arg3->left = node;
    header = self->header;
    if (arg3 == header) {
        header->parent = node;
        header->right = node;
    } else if (arg3 == header->left) {
        header->left = node;
    }

inserted: ;
    Node *x = node;
    while (x != self->header->parent) {
        Node *p = x->parent;
        if (p->color != 0) {
            break;
        }

        Node *g = p->parent;
        if (p == g->left) {
            Node *u = g->right;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                g->color = 0;
                x = g;
            } else {
                if (x == p->right) {
                    x = p;
                    CALL(CritSec_Enter, &lock30);

                    Node *pc = x;
                    Node *r = pc->right;
                    pc->right = r->left;
                    if (r->left != Tree_GetNil_48f6b0()) {
                        r->left->parent = pc;
                    }
                    r->parent = pc->parent;

                    Node *h2 = self->header;
                    if (pc == h2->parent) {
                        h2->parent = r;
                    } else {
                        Node *gp = pc->parent;
                        if (pc == gp->left) {
                            gp->left = r;
                        } else {
                            gp->right = r;
                        }
                    }

                    r->left = pc;
                    pc->parent = r;

                    CALL_THIS(AT_CritSec_Leave, &lock30);
                }

                Node *px = x->parent;
                px->color = 1;
                Node *pp = x->parent;
                Node *gg = pp->parent;
                gg->color = 0;

                Node *gcur = x->parent->parent;
                CALL(CritSec_Enter, &lock34);

                Node *l = gcur->left;
                gcur->left = l->right;
                if (l->right != Tree_GetNil_48f6b0()) {
                    l->right->parent = gcur;
                }
                l->parent = gcur->parent;

                Node *h3 = self->header;
                if (gcur == h3->parent) {
                    h3->parent = l;
                } else {
                    Node *gp2 = gcur->parent;
                    if (gcur == gp2->right) {
                        gp2->right = l;
                    } else {
                        gp2->left = l;
                    }
                }

                l->right = gcur;
                gcur->parent = l;

                CALL_THIS(AT_CritSec_Leave, &lock34);
            }
        } else {
            Node *u = g->left;
            if (u->color == 0) {
                p->color = 1;
                u->color = 1;
                g->color = 0;
                x = g;
            } else {
                if (x == p->left) {
                    x = p;
                    CALL(CritSec_Enter, &lock2c);

                    Node *pc = x;
                    Node *l = pc->left;
                    pc->left = l->right;
                    if (l->right != Tree_GetNil_48f6b0()) {
                        l->right->parent = pc;
                    }
                    l->parent = pc->parent;

                    Node *h3 = self->header;
                    if (pc == h3->parent) {
                        h3->parent = l;
                    } else {
                        Node *gp = pc->parent;
                        if (pc == gp->right) {
                            gp->right = l;
                        } else {
                            gp->left = l;
                        }
                    }

                    l->right = pc;
                    pc->parent = l;

                    CALL_THIS(AT_CritSec_Leave, &lock2c);
                }

                Node *px = x->parent;
                px->color = 1;
                Node *pp = x->parent;
                Node *gg = pp->parent;
                gg->color = 0;

                Node *gcur = x->parent->parent;
                CALL(CritSec_Enter, &lock10);

                Node *r = gcur->right;
                gcur->right = r->left;
                if (r->left != Tree_GetNil_48f6b0()) {
                    r->left->parent = gcur;
                }
                r->parent = gcur->parent;

                Node *h4 = self->header;
                if (gcur == h4->parent) {
                    h4->parent = r;
                } else {
                    Node *gp2 = gcur->parent;
                    if (gcur == gp2->left) {
                        gp2->left = r;
                    } else {
                        gp2->right = r;
                    }
                }

                r->left = gcur;
                gcur->parent = r;

                CALL_THIS(AT_CritSec_Leave, &lock10);
            }
        }
    }

    header = self->header;
    Node *root = header->parent;
    root->color = 1;
    *out = node;

    CALL_THIS(AT_CritSec_Leave, &lock0);
    return out;
}
