#include "../pixels.h"
#include "../types/surface.h"

typedef struct MNode MNode;
struct MNode {
    MNode *left;   /* 0x00 */
    MNode *parent; /* 0x04 */
    MNode *right;  /* 0x08 */
    int val;       /* 0x0c */
    int color;     /* 0x10  0 = red, 1 = black */
};
_Static_assert(offsetof(MNode, left) == 0 && offsetof(MNode, parent) == 4
    && offsetof(MNode, right) == 8 && offsetof(MNode, color) == 0x10, "MNode");

#define MNIL (GAME_VAR(MNode *, ADDR(Surface_RegistryNil)))

/* one rotation step of the red-black tree, under the registry's lock */
static void Tree_RotateLeft(MNode *head, MNode *place) {
    uint32_t lock;
    MNode *raised;
    CALL(CritSec_Enter, &lock);
    raised = place->right;
    place->right = raised->left;
    if (raised->left != MNIL) raised->left->parent = place;
    raised->parent = place->parent;
    if (place == head->parent) head->parent = raised;
    else if (place == place->parent->left) place->parent->left = raised;
    else place->parent->right = raised;
    raised->left = place;
    place->parent = raised;
    CALL_THIS(AT_CritSec_Leave, &lock);
}

static void Tree_RotateRight(MNode *head, MNode *place) {
    uint32_t lock;
    MNode *raised;
    CALL(CritSec_Enter, &lock);
    raised = place->left;
    place->left = raised->right;
    if (raised->right != MNIL) raised->right->parent = place;
    raised->parent = place->parent;
    if (place == head->parent) head->parent = raised;
    else if (place == place->parent->right) place->parent->right = raised;
    else place->parent->left = raised;
    raised->right = place;
    place->parent = raised;
    CALL_THIS(AT_CritSec_Leave, &lock);
}

/* std::map (red-black tree) erase(iterator): returns the iterator after the erased node via out */
GAME_FN(0x4ac6b0, THISCALL, uint32_t *, SurfaceSet_Erase, (SurfaceSet *self, uint32_t *out, MNode *it)) {
    MNode *erased = it;
    MNode *next = it;
    MNode *moved, *child, *node, *sibling, *head;
    uint32_t lock, min_lock;

    CALL(SurfaceSet_IterNext, &next);
    CALL(CritSec_Enter, &lock);

    moved = erased;
    child = erased->left;
    if (child == MNIL) {
        child = erased->right;
    } else {
        node = erased->right;
        if (node != MNIL) {
            CALL(CritSec_Enter, &min_lock);
            while (node->left != MNIL) node = node->left;
            CALL_THIS(AT_CritSec_Leave, &min_lock);
            child = node->right;
            moved = node;
            if (moved != erased) {
                /* erased has two children and its successor sits deeper: move the successor into erased's place */
                head = (MNode *)self->head;
                erased->left->parent = moved;
                moved->left = erased->left;
                if (moved == erased->right) {
                    child->parent = moved;
                } else {
                    child->parent = moved->parent;
                    moved->parent->left = child;
                    moved->right = erased->right;
                    erased->right->parent = moved;
                }
                if (head->parent == erased) head->parent = moved;
                else if (erased->parent->left == erased) erased->parent->left = moved;
                else erased->parent->right = moved;
                moved->parent = erased->parent;
                {
                    int color = moved->color;
                    moved->color = erased->color;
                    erased->color = color;
                }
                moved = erased;
                goto fixup;
            }
        }
    }

    /* unlink erased, with child taking its place */
    child->parent = moved->parent;
    head = (MNode *)self->head;
    if (head->parent == erased) {
        head->parent = child;
    } else if (erased->parent->left == erased) {
        erased->parent->left = child;
    } else {
        erased->parent->right = child;
    }
    head = (MNode *)self->head;
    if (head->left == erased) {
        if (erased->right == MNIL) {
            head->left = erased->parent;
        } else {
            CALL(CritSec_Enter, &min_lock);
            node = child;
            while (node->left != MNIL) node = node->left;
            CALL_THIS(AT_CritSec_Leave, &min_lock);
            ((MNode *)self->head)->left = node;
        }
    }
    head = (MNode *)self->head;
    if (head->right == erased) {
        if (erased->left == MNIL) {
            head->right = erased->parent;
        } else {
            CALL(CritSec_Enter, &min_lock);
            node = child;
            while (node->right != MNIL) node = node->right;
            CALL_THIS(AT_CritSec_Leave, &min_lock);
            ((MNode *)self->head)->right = node;
        }
    }

fixup:
    head = (MNode *)self->head;
    if (moved->color == 1) {
        while (child != head->parent && child->color == 1) {
            MNode *parent = child->parent;
            if (child == parent->left) {
                sibling = parent->right;
                if (sibling->color == 0) {
                    sibling->color = 1;
                    child->parent->color = 0;
                    Tree_RotateLeft(head, child->parent);
                    sibling = child->parent->right;
                }
                if (sibling->left->color == 1 && sibling->right->color == 1) {
                    sibling->color = 0;
                } else {
                    if (sibling->right->color == 1) {
                        sibling->left->color = 1;
                        sibling->color = 0;
                        Tree_RotateRight(head, sibling);
                        sibling = child->parent->right;
                    }
                    sibling->color = child->parent->color;
                    child->parent->color = 1;
                    sibling->right->color = 1;
                    Tree_RotateLeft(head, child->parent);
                    break;
                }
            } else {
                sibling = parent->left;
                if (sibling->color == 0) {
                    sibling->color = 1;
                    child->parent->color = 0;
                    Tree_RotateRight(head, child->parent);
                    sibling = child->parent->left;
                }
                if (sibling->right->color == 1 && sibling->left->color == 1) {
                    sibling->color = 0;
                } else {
                    if (sibling->left->color == 1) {
                        sibling->right->color = 1;
                        sibling->color = 0;
                        Tree_RotateLeft(head, sibling);
                        sibling = child->parent->left;
                    }
                    sibling->color = child->parent->color;
                    child->parent->color = 1;
                    sibling->left->color = 1;
                    Tree_RotateRight(head, child->parent);
                    break;
                }
            }
            child = child->parent;
        }
        child->color = 1;
    }

    CALL(Mem_Free, erased);
    self->count -= 1;
    *out = (uint32_t)next;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return out;
}
