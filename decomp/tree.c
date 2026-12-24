/* The compiler's std::map: a red-black tree. The original has a copy for each type of map, with the colour behind the key and value */
#include "decomp.h"

struct node { struct node *left, *up, *right; uint32_t pair[]; };
struct tree { uint32_t unk0; struct node *head; uint32_t unk8, size; };   /* the head's links: first, root, last */
enum { RED, BLACK };

#define COLOR(n) FIELD(uint32_t, n, color)
#define INLINE static inline __attribute__((always_inline))
#define LOCK uint32_t lock; CALL_THIS(0x5c1e2d, &lock)
#define UNLOCK CALL_THIS(0x5c1ec9, &lock)

INLINE struct node *first(struct node *n, struct node *const *nil) { LOCK; while (n->left != *nil) n = n->left; UNLOCK; return n; }
INLINE struct node *last(struct node *n, struct node *const *nil) { LOCK; while (n->right != *nil) n = n->right; UNLOCK; return n; }

INLINE void rotate_left(struct tree *t, struct node *n, struct node *const *nil) {
    LOCK;
    struct node *m = n->right;
    n->right = m->left;
    if (m->left != *nil) m->left->up = n;
    m->up = n->up;
    if (n == t->head->up) t->head->up = m;
    else if (n == n->up->left) n->up->left = m;
    else n->up->right = m;
    m->left = n;
    n->up = m;
    UNLOCK;
}
INLINE void rotate_right(struct tree *t, struct node *n, struct node *const *nil) {
    LOCK;
    struct node *m = n->left;
    n->left = m->right;
    if (m->right != *nil) m->right->up = n;
    m->up = n->up;
    if (n == t->head->up) t->head->up = m;
    else if (n == n->up->right) n->up->right = m;
    else n->up->left = m;
    m->right = n;
    n->up = m;
    UNLOCK;
}

INLINE void next(struct node **it, struct node *const *nil) {
    LOCK;
    struct node *n = *it;
    if (n->right != *nil) *it = first(n->right, nil);
    else {
        while (*it == (n = n->up)->right) *it = n;
        if ((*it)->right != n) *it = n;
    }
    UNLOCK;
}
INLINE void previous(struct node **it, struct node *const *nil, int color) {
    LOCK;
    struct node *n = *it;
    if (COLOR(n) == RED && n->up->up == n) *it = n->right;   /* from the end */
    else if (n->left != *nil) *it = last(n->left, nil);
    else {
        while (*it == (n = n->up)->left) *it = n;
        *it = n;
    }
    UNLOCK;
}

INLINE struct node **erase(struct tree *t, struct node **out, struct node *at, struct node *const *nil, int color, uint32_t next, int destroy) {
    struct node *gone = at, *n, *m = at;
    CALL_THIS(next, &at);
    LOCK;
    if (gone->left == *nil) n = gone->right;
    else if (gone->right == *nil) n = gone->left;
    else m = first(gone->right, nil), n = m->right;
    if (m == gone) {
        n->up = m->up;
        if (t->head->up == gone) t->head->up = n;
        else if (gone->up->left == gone) gone->up->left = n;
        else gone->up->right = n;
        if (t->head->left == gone) t->head->left = gone->right == *nil ? gone->up : first(n, nil);
        if (t->head->right == gone) t->head->right = gone->left == *nil ? gone->up : last(n, nil);
    } else {
        gone->left->up = m;
        m->left = gone->left;
        if (m == gone->right) n->up = m;
        else {
            n->up = m->up;
            m->up->left = n;
            m->right = gone->right;
            gone->right->up = m;
        }
        if (t->head->up == gone) t->head->up = m;
        else if (gone->up->left == gone) gone->up->left = m;
        else gone->up->right = m;
        m->up = gone->up;
        uint32_t c = COLOR(gone);
        COLOR(gone) = COLOR(m);
        COLOR(m) = c;
    }
    if (COLOR(gone) == BLACK) {
        while (n != t->head->up && COLOR(n) == BLACK) {
            struct node *w;
            if (n == n->up->left) {
                w = n->up->right;
                if (COLOR(w) == RED) {
                    COLOR(w) = BLACK;
                    COLOR(n->up) = RED;
                    rotate_left(t, n->up, nil);
                    w = n->up->right;
                }
                if (COLOR(w->left) != BLACK || COLOR(w->right) != BLACK) {
                    if (COLOR(w->right) == BLACK) {
                        COLOR(w->left) = BLACK;
                        COLOR(w) = RED;
                        rotate_right(t, w, nil);
                        w = n->up->right;
                    }
                    COLOR(w) = COLOR(n->up);
                    COLOR(n->up) = BLACK;
                    COLOR(w->right) = BLACK;
                    rotate_left(t, n->up, nil);
                    break;
                }
            } else {
                w = n->up->left;
                if (COLOR(w) == RED) {
                    COLOR(w) = BLACK;
                    COLOR(n->up) = RED;
                    rotate_right(t, n->up, nil);
                    w = n->up->left;
                }
                if (COLOR(w->right) != BLACK || COLOR(w->left) != BLACK) {
                    if (COLOR(w->left) == BLACK) {
                        COLOR(w->right) = BLACK;
                        COLOR(w) = RED;
                        rotate_left(t, w, nil);
                        w = n->up->left;
                    }
                    COLOR(w) = COLOR(n->up);
                    COLOR(n->up) = BLACK;
                    COLOR(w->left) = BLACK;
                    rotate_right(t, n->up, nil);
                    break;
                }
            }
            COLOR(w) = RED;
            n = n->up;
        }
        COLOR(n) = BLACK;
    }
    if (destroy) CALL_THIS(FIELD(uint32_t, gone->pair[0], 0), gone->pair, 0);
    CALL_CDECL(0x54a2d0, gone);
    t->size--;
    *out = at;
    UNLOCK;
    return out;
}

/* everything below a node, and the node */
INLINE void erase_all(struct tree *t, struct node *n, struct node *const *nil, uint32_t self, int destroy) {
    LOCK;
    while (n != *nil) {
        struct node *left;
        CALL_THIS(self, t, n->right);
        left = n->left;
        if (destroy) CALL_THIS(FIELD(uint32_t, n->pair[0], 0), n->pair, 0);
        CALL_CDECL(0x54a2d0, n);
        n = left;
    }
    UNLOCK;
}

#define NIL(addr) ((struct node *const *)addr)
#define TREE_NEXT(addr, nil) GAME_FN(addr, THISCALL, void, Next_##addr, (struct node **it)) { next(it, NIL(nil)); }
#define TREE_PREVIOUS(addr, nil, color) GAME_FN(addr, THISCALL, void, Previous_##addr, (struct node **it)) { previous(it, NIL(nil), color); }
#define TREE_ERASE(addr, nil, color, next, destroy) \
GAME_FN(addr, THISCALL, struct node **, Erase_##addr, (struct tree *t, struct node **out, struct node *at)) { return erase(t, out, at, NIL(nil), color, next, destroy); }
#define TREE_ERASE_ALL(addr, nil, destroy) \
GAME_FN(addr, THISCALL, void, EraseAll_##addr, (struct tree *t, struct node *n)) { erase_all(t, n, NIL(nil), addr, destroy); }

TREE_NEXT(0x48f070, 0x5f3448)
TREE_PREVIOUS(0x48f9c0, 0x5f3448, 0x1c)
TREE_ERASE(0x48f120, 0x5f3448, 0x1c, 0x48f070, 1)
TREE_ERASE_ALL(0x48f620, 0x5f3448, 1)
TREE_PREVIOUS(0x4963a0, 0x5f3514, 0x14)
TREE_NEXT(0x5461d0, 0x5f6de8)
TREE_ERASE(0x545c20, 0x5f6de8, 0x10, 0x5461d0, 0)
TREE_ERASE_ALL(0x546140, 0x5f6de8, 0)
TREE_ERASE(0x54a6a0, 0xa52e88, 0x10, 0x54ac50, 0)
TREE_ERASE_ALL(0x54abc0, 0xa52e88, 0)
TREE_PREVIOUS(0x5660e0, 0xa53744, 0x10)
TREE_ERASE(0x565780, 0xa53744, 0x10, 0x566030, 0)
