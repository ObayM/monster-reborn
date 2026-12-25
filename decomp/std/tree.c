/* Map insert, erase, bounds and iteration */
#include "../pixels.h"
#include "../types/surface.h"

/* first node of a list, through the out pointer */
GAME_FN(0x4128d0, THISCALL, uint32_t *, DwordMap_Begin, (uint8_t *self, uint32_t *out))
{
    *out = *(uint32_t *)FIELD(uint32_t, self, 4);
    return out;
}

/* std::map<uint,...>::insert(unique): finds the insert position for *key, returns pair<iterator,bool> via out.
 * The tree header holds leftmost, root and rightmost at [0],[1],[2]; a node holds left, parent, right and the key. */
GAME_FN(0x4128e0, THISCALL, uint32_t *, DwordMap_InsertUnique, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t slot[3] = {0, 0, 0};   /* iterator for DwordMap_Prev, lock argument for CritSec_Enter, inserted flag */
    uint32_t *header = (uint32_t *)self[1];
    uint32_t *parent, *where, *inserted, *nil;
    uint32_t goes_left;

    parent = header;
    goes_left = 1;
    where = (uint32_t *)header[1];
    CALL(CritSec_Enter, (uint32_t)&slot[1]);
    nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    if (where != nil) {
        uint32_t k = *key;
        do {
            parent = where;
            goes_left = (k < parent[3]) ? 1 : 0;
            if (goes_left) where = (uint32_t *)parent[0];
            else where = (uint32_t *)parent[2];
        } while (where != nil);
    }
    CALL(CritSec_Leave);
    if (FIELD(uint8_t, self, 8) != 0) {
        inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
        ((uint8_t *)&slot[2])[0] = 1;
        out[0] = *inserted;
        out[1] = slot[2];
        return out;
    }
    {
        uint32_t *prev = parent;
        slot[0] = (uint32_t)parent;
        if (goes_left) {
            if (parent == *(uint32_t **)self[1]) {
                inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
                ((uint8_t *)&slot[2])[0] = 1;
                out[0] = *inserted;
                out[1] = slot[2];
                return out;
            }
            CALL(DwordMap_Prev, &slot[0]);
            prev = (uint32_t *)slot[0];
        }
        if (prev[3] < *key) {
            inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
            ((uint8_t *)&slot[2])[0] = 1;
            out[0] = *inserted;
            out[1] = slot[2];
            return out;
        }
        ((uint8_t *)&slot[2])[0] = 0;
        out[0] = (uint32_t)prev;
        out[1] = slot[2];
        return out;
    }
}

/* counts elements in a range by stepping an iterator, then calls DwordMap_EraseRange on the range */
GAME_FN(0x412a10, THISCALL, uint32_t, DwordMap_EraseKey, (uint32_t self, uint32_t key)) {
    uint32_t end = CALL(DwordMap_UpperBound, self, key);
    uint32_t begin = CALL(DwordMap_LowerBound, self, key);
    uint32_t count = 0;
    uint32_t it = begin;
    while (it != end) {
        count++;
        CALL(DwordMap_Next, &it);
    }
    CALL(DwordMap_EraseRange, self, &it, begin, end);
    return count;
}

/* node of the map's red-black tree: the nil sentinel is shared, DwordMap_Nil points to it */
#define MAP_NIL ((TreeNode *)DwordMap_Nil)

/* tree iterator operator++ (in-order successor), with a lock object held on the stack */
GAME_FN(0x412a60, THISCALL, uint32_t, DwordMap_Next, (TreeNode **self)) {
    uint32_t outer_lock, inner_lock;
    TreeNode *node, *parent;

    CALL(CritSec_Enter, &outer_lock);
    node = (*self)->right;
    if (node != MAP_NIL) {
        CALL(CritSec_Enter, &inner_lock);
        while (node->left != MAP_NIL)
            node = node->left;
        CALL_THIS(AT_CritSec_Leave, &inner_lock);
        *self = node;
    } else {
        parent = (*self)->parent;
        if (*self == parent->right) {
            do {
                *self = parent;
                parent = parent->parent;
            } while (*self == parent->right);
        }
        if ((*self)->right != parent)
            *self = parent;
    }
    return CALL_THIS(AT_CritSec_Leave, &outer_lock);
}

/* a node of the red-black tree. The head's parent is the root, its left and right the first and last node */
typedef struct {
    uint32_t unknown_0;
    TreeNode *head;
    uint32_t unknown_8;
    uint32_t size;
} Tree;

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one node at a time */
GAME_FN(0x412cd0, THISCALL, uint32_t *, DwordMap_EraseRange, (Tree *self, uint32_t *out, TreeNode *first, TreeNode *last)) {
    uint32_t lock[2];
    uint32_t erased[2];

    if (self->size != 0 && first == self->head->left && last == self->head) {
        CALL(CritSec_Enter, &lock[0]);
        TreeNode *node = self->head->parent;
        CALL(CritSec_Enter, &last);
        while (node != (TreeNode *)DwordMap_Nil) {
            CALL(DwordMap_DeleteSubtree, self, node->right);
            TreeNode *left = node->left;
            CALL(Mem_Free, node);
            node = left;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        self->head->parent = (TreeNode *)DwordMap_Nil;
        self->size = 0;
        self->head->left = self->head;
        self->head->right = self->head;
        *out = (uint32_t)self->head->left;
        CALL_THIS(AT_CritSec_Leave, &lock[0]);
        return out;
    }

    while (first != last) {
        TreeNode *node = first;
        CALL(DwordMap_Next, &first);
        CALL(DwordMap_EraseNode, self, &erased[0], node);
    }
    *out = (uint32_t)first;
    return out;
}

/* words of a red-black tree node. The head's parent is the root, its left and right the first and last node */
enum { WORD_LEFT, WORD_PARENT, WORD_RIGHT, WORD_VALUE, WORD_BLACK };

/* words of the tree */
enum { TREE_HEAD = 1, TREE_SIZE = 3 };

#define NODE(word) ((uint32_t *)(word))

static void RotateLeft(uint32_t *tree, uint32_t *node, uint32_t *lock)
{
    CALL(CritSec_Enter, lock);
    uint32_t *child = NODE(node[WORD_RIGHT]);
    node[WORD_RIGHT] = child[WORD_LEFT];
    if (child[WORD_LEFT] != DwordMap_Nil)
        NODE(child[WORD_LEFT])[WORD_PARENT] = (uint32_t)node;
    child[WORD_PARENT] = node[WORD_PARENT];
    uint32_t *head = NODE(tree[TREE_HEAD]);
    if (node == NODE(head[WORD_PARENT])) {
        head[WORD_PARENT] = (uint32_t)child;
    } else {
        uint32_t *up = NODE(node[WORD_PARENT]);
        if (node == NODE(up[WORD_LEFT]))
            up[WORD_LEFT] = (uint32_t)child;
        else
            up[WORD_RIGHT] = (uint32_t)child;
    }
    child[WORD_LEFT] = (uint32_t)node;
    node[WORD_PARENT] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void RotateRight(uint32_t *tree, uint32_t *node, uint32_t *lock)
{
    CALL(CritSec_Enter, lock);
    uint32_t *child = NODE(node[WORD_LEFT]);
    node[WORD_LEFT] = child[WORD_RIGHT];
    if (child[WORD_RIGHT] != DwordMap_Nil)
        NODE(child[WORD_RIGHT])[WORD_PARENT] = (uint32_t)node;
    child[WORD_PARENT] = node[WORD_PARENT];
    uint32_t *head = NODE(tree[TREE_HEAD]);
    if (node == NODE(head[WORD_PARENT])) {
        head[WORD_PARENT] = (uint32_t)child;
    } else {
        uint32_t *up = NODE(node[WORD_PARENT]);
        if (node == NODE(up[WORD_RIGHT]))
            up[WORD_RIGHT] = (uint32_t)child;
        else
            up[WORD_LEFT] = (uint32_t)child;
    }
    child[WORD_RIGHT] = (uint32_t)node;
    node[WORD_PARENT] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* red-black tree node insert + rebalance (std::map/set _Insert); returns out */
GAME_FN(0x412e00, THISCALL, uint32_t *, DwordMap_InsertAt,
        (uint32_t *self, uint32_t *out, uint32_t flag, uint32_t *where, uint32_t *key)) {
    uint32_t lock[4];
    uint32_t rotate_lock[4];
    CALL(CritSec_Enter, lock);
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[WORD_PARENT] = (uint32_t)where;
    node[WORD_BLACK] = 0;
    node[WORD_LEFT] = DwordMap_Nil;
    node[WORD_RIGHT] = DwordMap_Nil;
    CALL(Vector_ConstructDword, &node[WORD_VALUE], key);
    self[TREE_SIZE] += 1;

    if (where == NODE(self[TREE_HEAD]) || flag != DwordMap_Nil || *key < where[WORD_VALUE]) {
        where[WORD_LEFT] = (uint32_t)node;
        uint32_t *head = NODE(self[TREE_HEAD]);
        if (where == head) {
            head[WORD_PARENT] = (uint32_t)node;
            NODE(self[TREE_HEAD])[WORD_RIGHT] = (uint32_t)node;
        } else if (where == NODE(head[WORD_LEFT])) {
            head[WORD_LEFT] = (uint32_t)node;
        }
    } else {
        where[WORD_RIGHT] = (uint32_t)node;
        uint32_t *head = NODE(self[TREE_HEAD]);
        if (where == NODE(head[WORD_RIGHT]))
            head[WORD_RIGHT] = (uint32_t)node;
    }

    uint32_t *x = node;
    while (x != NODE(NODE(self[TREE_HEAD])[WORD_PARENT])) {
        uint32_t *parent = NODE(x[WORD_PARENT]);
        if (parent[WORD_BLACK] != 0)
            break;
        uint32_t *grandparent = NODE(parent[WORD_PARENT]);
        if (parent == NODE(grandparent[WORD_LEFT])) {
            uint32_t *uncle = NODE(grandparent[WORD_RIGHT]);
            if (uncle[WORD_BLACK] == 0) {
                parent[WORD_BLACK] = 1;
                uncle[WORD_BLACK] = 1;
                NODE(NODE(x[WORD_PARENT])[WORD_PARENT])[WORD_BLACK] = 0;
                x = NODE(NODE(x[WORD_PARENT])[WORD_PARENT]);
            } else {
                if (x == NODE(parent[WORD_RIGHT])) {
                    x = parent;
                    RotateLeft(self, x, rotate_lock);
                }
                NODE(x[WORD_PARENT])[WORD_BLACK] = 1;
                NODE(NODE(x[WORD_PARENT])[WORD_PARENT])[WORD_BLACK] = 0;
                RotateRight(self, NODE(NODE(x[WORD_PARENT])[WORD_PARENT]), rotate_lock);
            }
        } else {
            uint32_t *uncle = NODE(grandparent[WORD_LEFT]);
            if (uncle[WORD_BLACK] == 0) {
                parent[WORD_BLACK] = 1;
                uncle[WORD_BLACK] = 1;
                NODE(NODE(x[WORD_PARENT])[WORD_PARENT])[WORD_BLACK] = 0;
                x = NODE(NODE(x[WORD_PARENT])[WORD_PARENT]);
            } else {
                if (x == NODE(parent[WORD_LEFT])) {
                    x = parent;
                    RotateRight(self, x, rotate_lock);
                }
                NODE(x[WORD_PARENT])[WORD_BLACK] = 1;
                NODE(NODE(x[WORD_PARENT])[WORD_PARENT])[WORD_BLACK] = 0;
                RotateLeft(self, NODE(NODE(x[WORD_PARENT])[WORD_PARENT]), rotate_lock);
            }
        }
    }

    NODE(NODE(self[TREE_HEAD])[WORD_PARENT])[WORD_BLACK] = 1;
    out[0] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}

typedef uint32_t EraseNodeU;

#define NIL (GAME_VAR(EraseNodeU *, ADDR(DwordMap_Nil)))

/* A node is five dwords: left, parent, right, value and colour; tree[1] is the head sentinel. */
static void RotL(EraseNodeU *tree, EraseNodeU *node, EraseNodeU *lock) {
    EraseNodeU *pivot, *head, *parent;
    CALL(CritSec_Enter, lock);
    pivot = (EraseNodeU *)node[2];
    node[2] = pivot[0];
    if ((EraseNodeU *)pivot[0] != NIL) ((EraseNodeU *)pivot[0])[1] = (EraseNodeU)node;
    pivot[1] = node[1];
    head = (EraseNodeU *)tree[1];
    if (node == (EraseNodeU *)head[1]) {
        head[1] = (EraseNodeU)pivot;
    } else {
        parent = (EraseNodeU *)node[1];
        if (node == (EraseNodeU *)parent[0]) parent[0] = (EraseNodeU)pivot;
        else parent[2] = (EraseNodeU)pivot;
    }
    pivot[0] = (EraseNodeU)node;
    node[1] = (EraseNodeU)pivot;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void RotR(EraseNodeU *tree, EraseNodeU *node, EraseNodeU *lock) {
    EraseNodeU *pivot, *head, *parent;
    CALL(CritSec_Enter, lock);
    pivot = (EraseNodeU *)node[0];
    node[0] = pivot[2];
    if ((EraseNodeU *)pivot[2] != NIL) ((EraseNodeU *)pivot[2])[1] = (EraseNodeU)node;
    pivot[1] = node[1];
    head = (EraseNodeU *)tree[1];
    if (node == (EraseNodeU *)head[1]) {
        head[1] = (EraseNodeU)pivot;
    } else {
        parent = (EraseNodeU *)node[1];
        if (node == (EraseNodeU *)parent[2]) parent[2] = (EraseNodeU)pivot;
        else parent[0] = (EraseNodeU)pivot;
    }
    pivot[2] = (EraseNodeU)node;
    node[1] = (EraseNodeU)pivot;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* red-black tree (std::map/set) erase(iterator): unlinks node, rebalances, frees it, returns iterator in *out */
GAME_FN(0x413100, THISCALL, EraseNodeU *, DwordMap_EraseNode, (EraseNodeU *self, EraseNodeU *out, EraseNodeU *pos)) {
    EraseNodeU searchLock = 0, treeLock = 0, lock = 0;
    EraseNodeU *node = pos;
    EraseNodeU *freed = node;
    EraseNodeU *child, *other, *head, *parent, *temp;

    CALL(DwordMap_Next, &pos);
    CALL(CritSec_Enter, &lock);

    child = (EraseNodeU *)node[0];
    if (child == NIL) {
        child = (EraseNodeU *)node[2];
        goto simple;
    }
    other = (EraseNodeU *)node[2];
    if (other == NIL) goto simple;

    CALL(CritSec_Enter, &searchLock);
    {
        EraseNodeU *e = (EraseNodeU *)other[0];
        while (e != NIL) { other = e; e = (EraseNodeU *)other[0]; }
    }
    CALL_THIS(AT_CritSec_Leave, &searchLock);
    child = (EraseNodeU *)other[2];
    freed = other;
    if (other == node) goto simple;

    ((EraseNodeU *)node[0])[1] = (EraseNodeU)other;
    other[0] = node[0];
    if (other == (EraseNodeU *)node[2]) {
        child[1] = (EraseNodeU)other;
    } else {
        child[1] = other[1];
        ((EraseNodeU *)other[1])[0] = (EraseNodeU)child;
        other[2] = node[2];
        ((EraseNodeU *)node[2])[1] = (EraseNodeU)other;
    }
    head = (EraseNodeU *)self[1];
    if ((EraseNodeU *)head[1] == node) {
        head[1] = (EraseNodeU)other;
    } else {
        parent = (EraseNodeU *)node[1];
        if ((EraseNodeU *)parent[0] == node) parent[0] = (EraseNodeU)other;
        else parent[2] = (EraseNodeU)other;
    }
    freed = node;
    other[1] = node[1];
    {
        EraseNodeU c = other[4];
        other[4] = node[4];
        node[4] = c;
    }
    goto fixup;

simple:
    child[1] = freed[1];
    head = (EraseNodeU *)self[1];
    if ((EraseNodeU *)head[1] == node) {
        head[1] = (EraseNodeU)child;
    } else {
        parent = (EraseNodeU *)node[1];
        if ((EraseNodeU *)parent[0] == node) parent[0] = (EraseNodeU)child;
        else parent[2] = (EraseNodeU)child;
    }
    head = (EraseNodeU *)self[1];
    if ((EraseNodeU *)head[0] == node) {
        if ((EraseNodeU *)node[2] == NIL) {
            head[0] = node[1];
        } else {
            CALL(CritSec_Enter, &treeLock);
            other = child;
            {
                EraseNodeU *e = (EraseNodeU *)child[0];
                while (e != NIL) { other = e; e = (EraseNodeU *)other[0]; }
            }
            CALL_THIS(AT_CritSec_Leave, &treeLock);
            head = (EraseNodeU *)self[1];
            head[0] = (EraseNodeU)other;
        }
    }
    head = (EraseNodeU *)self[1];
    if ((EraseNodeU *)head[2] == node) {
        if ((EraseNodeU *)node[0] == NIL) {
            head[2] = node[1];
        } else {
            CALL(CritSec_Enter, &treeLock);
            other = child;
            {
                EraseNodeU *e = (EraseNodeU *)child[2];
                while (e != NIL) { other = e; e = (EraseNodeU *)other[2]; }
            }
            CALL_THIS(AT_CritSec_Leave, &treeLock);
            head = (EraseNodeU *)self[1];
            head[2] = (EraseNodeU)other;
        }
    }

fixup:
    if (freed[4] == 1) {
        while (child != (EraseNodeU *)((EraseNodeU *)self[1])[1] && child[4] == 1) {
            parent = (EraseNodeU *)child[1];
            if (child == (EraseNodeU *)parent[0]) {
                other = (EraseNodeU *)parent[2];
                if (other[4] == 0) {
                    other[4] = 1;
                    ((EraseNodeU *)child[1])[4] = 0;
                    RotL(self, (EraseNodeU *)child[1], &treeLock);
                    other = (EraseNodeU *)((EraseNodeU *)child[1])[2];
                }
                if (((EraseNodeU *)other[0])[4] == 1 && ((EraseNodeU *)other[2])[4] == 1) {
                    other[4] = 0;
                    child = (EraseNodeU *)child[1];
                    continue;
                }
                if (((EraseNodeU *)other[2])[4] == 1) {
                    ((EraseNodeU *)other[0])[4] = 1;
                    other[4] = 0;
                    RotR(self, other, &treeLock);
                    other = (EraseNodeU *)((EraseNodeU *)child[1])[2];
                }
                other[4] = ((EraseNodeU *)child[1])[4];
                ((EraseNodeU *)child[1])[4] = 1;
                ((EraseNodeU *)other[2])[4] = 1;
                RotL(self, (EraseNodeU *)child[1], &treeLock);
                break;
            } else {
                other = (EraseNodeU *)parent[0];
                if (other[4] == 0) {
                    other[4] = 1;
                    ((EraseNodeU *)child[1])[4] = 0;
                    RotR(self, (EraseNodeU *)child[1], &treeLock);
                    other = (EraseNodeU *)((EraseNodeU *)child[1])[0];
                }
                if (((EraseNodeU *)other[2])[4] == 1 && ((EraseNodeU *)other[0])[4] == 1) {
                    other[4] = 0;
                    child = (EraseNodeU *)child[1];
                    continue;
                }
                if (((EraseNodeU *)other[0])[4] == 1) {
                    ((EraseNodeU *)other[2])[4] = 1;
                    other[4] = 0;
                    RotL(self, other, &treeLock);
                    other = (EraseNodeU *)((EraseNodeU *)child[1])[0];
                }
                other[4] = ((EraseNodeU *)child[1])[4];
                ((EraseNodeU *)child[1])[4] = 1;
                ((EraseNodeU *)other[0])[4] = 1;
                RotR(self, (EraseNodeU *)child[1], &treeLock);
                break;
            }
        }
        child[4] = 1;
    }
    CALL(Mem_Free, freed);
    self[3] = self[3] - 1;
    *out = (EraseNodeU)pos;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return out;
}

GAME_FN(0x413620, THISCALL, uint32_t *, DwordMap_FindLower, (uint32_t *self, uint32_t *out, uint32_t *key))
{
    *out = CALL(DwordMap_LowerBound, self, key);
    return out;
}

GAME_FN(0x413640, THISCALL, uint32_t *, DwordMap_FindUpper, (uint32_t *self, uint32_t *out, uint32_t *key))
{
    *out = CALL(DwordMap_UpperBound, self, key);
    return out;
}

/* erases a whole subtree of the map, depth first, under the map's lock */
GAME_FN(0x413660, THISCALL, uint32_t, DwordMap_DeleteSubtree, (void *self, uint32_t *node)) {
    uint32_t guard;
    uint32_t *cur = node;
    CALL(CritSec_Enter, &guard);
    if (cur != (uint32_t *)DwordMap_Nil) {
        do {
            CALL(DwordMap_DeleteSubtree, self, cur[2]);
            uint32_t *next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (cur != (uint32_t *)DwordMap_Nil);
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}

/* std::map-style iterator decrement (--it) on a node pointer stored at *self.
 * Node layout is left, parent, right; DwordMap_Nil is the shared nil sentinel. */
GAME_FN(0x4136f0, THISCALL, uint32_t, DwordMap_Prev, (uint32_t *self)) {
    uint32_t lockA[2];
    uint32_t lockB[2];
    uint32_t *node;

    CALL(CritSec_Enter, &lockA[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else {
        uint32_t left = node[0];
        if (left == DwordMap_Nil) {
            /* no left child: climb up while this node is its parent's left child */
            uint32_t *parent = (uint32_t *)node[1];
            if (*self == parent[0]) {
                do {
                    *self = (uint32_t)parent;
                    parent = (uint32_t *)parent[1];
                } while (*self == parent[0]);
            }
            *self = (uint32_t)parent;
        } else {
            /* left child exists: take its rightmost descendant */
            uint32_t *child = (uint32_t *)left;
            uint32_t *down;
            CALL(CritSec_Enter, &lockB[0]);
            down = (uint32_t *)child[2];
            if (down != (uint32_t *)DwordMap_Nil) {
                do {
                    child = down;
                    down = (uint32_t *)down[2];
                } while (down != (uint32_t *)DwordMap_Nil);
            }
            CALL_THIS(AT_CritSec_Leave, &lockB[0]);
            *self = (uint32_t)child;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lockA[0]);
}

/* std::map-style lower_bound on a locked tree: returns the first node whose key (at +0xc) is >= *key, else the head node */
GAME_FN(0x4137f0, THISCALL, uint32_t *, DwordMap_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock = 0;
    CALL(CritSec_Enter, &lock);
    uint32_t *match = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)match[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    if (node != nil) {
        uint32_t wanted = *key;
        do {
            if (node[3] < wanted) {
                node = (uint32_t *)node[2];      /* right */
            } else {
                match = node;
                node = (uint32_t *)node[0];      /* left */
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}

/* std::map-style upper-bound lookup: first node whose key (at +0xc) is greater than *key, else the head node */
GAME_FN(0x413840, THISCALL, uint32_t *, DwordMap_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *match;
    uint32_t *node;
    uint32_t *nil;

    CALL(CritSec_Enter, &guard);
    match = (uint32_t *)self[1];
    nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    node = (uint32_t *)match[1];
    if (node != nil) {
        do {
            if (*key < node[3]) {
                match = node;
                node = (uint32_t *)node[0];      /* left */
            } else {
                node = (uint32_t *)node[2];      /* right */
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return match;
}

/* counts how often DwordMap_Next steps an iterator from first to last */
GAME_FN(0x413a30, CDECLCALL, void, DwordMap_Distance, (uint32_t first, uint32_t last, int32_t *count)) {
    uint32_t it = first;
    while (it != last) {
        *count = *count + 1;
        CALL(DwordMap_Next, &it);
    }
}

/* inserts with a stack scratch pair, keeps the upper bytes of the result's second word,
   replaces its low byte, and writes the two-word result to out */
GAME_FN(0x44e060, THISCALL, uint32_t *, Map_InsertObjectList, (void *self, uint32_t *out, uint32_t arg)) {
    uint32_t entry[2];
    entry[0] = ORIG_STACK(uint32_t, 0x0);
    entry[1] = ORIG_STACK(uint32_t, 0x4);
    uint32_t *result = (uint32_t *)CALL(DwordMap_InsertUnique, self, entry, arg);
    uint32_t value = result[0];
    uint32_t count = result[1];
    *(uint8_t *)&entry[1] = (uint8_t)count;
    out[0] = value;
    out[1] = entry[1];
    return out;
}

/* copies a 4-byte value and a flag byte into the pair */
GAME_FN(0x458dc0, THISCALL, uint32_t, Pair_SetValueFlag, (void *self, const uint32_t *value_src, const uint8_t *flag_src)) {
    uint32_t value = *value_src;
    uint8_t flag = *flag_src;
    *(uint32_t *)self = value;
    *((uint8_t *)self + 4) = flag;
    return (uint32_t)self;
}

/* counts the entries between two tree iterators and returns the last node reached */
GAME_FN(0x458de0, CDECLCALL, uint32_t, Map_CountRange, (uint32_t begin, uint32_t end, uint32_t *count)) {
    uint32_t node = begin;
    while (begin != end) {
        *count += 1;
        node = CALL(DwordMap_Next, &begin);
    }
    return node;
}

/* constructor: stores two bytes and allocates a sentinel node in a global tree/list (head created lazily) */
GAME_FN(0x45d350, THISCALL, uint32_t, ObjectSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t critsec[2] = {0, 0};
    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, critsec);
    if (ObjectSet_Nil == 0) {
        uint32_t nil = CALL(Mem_Alloc, 0x14);
        FIELD(uint32_t, nil, 4) = 0;
        FIELD(uint32_t, nil, 0x10) = 1;
        ObjectSet_Nil = nil;
        FIELD(uint32_t, ObjectSet_Nil, 0) = 0;
        FIELD(uint32_t, ObjectSet_Nil, 8) = 0;
    }
    ObjectSet_NilUsers = ObjectSet_NilUsers + 1;

    uint32_t head = ObjectSet_Nil;
    uint32_t node = CALL(Mem_Alloc, 0x14);
    FIELD(uint32_t, node, 4) = head;
    FIELD(uint32_t, node, 0x10) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(AT_CritSec_Leave, critsec);
    return (uint32_t)self;
}

/* node of an object list: two ring links, the shared nil node it hangs on, a spare word, and a use count */
typedef struct ObjectListNode {
    struct ObjectListNode *next;   /* 0x00  itself for a fresh node, NULL in the nil node */
    struct ObjectListNode *nil;    /* 0x04  the shared nil node */
    struct ObjectListNode *prev;   /* 0x08  itself for a fresh node, NULL in the nil node */
    uint32_t spare;                /* 0x0c */
    uint32_t uses;                 /* 0x10 */
} ObjectListNode;

/* the list object itself: two id bytes, the first node, a flag byte and a count */
typedef struct ObjectList {
    uint8_t id_lo;             /* 0x00, from the low byte */
    uint8_t id_hi;             /* 0x01 */
    ObjectListNode *head;      /* 0x04 */
    uint8_t flag;              /* 0x08 */
    uint32_t count;            /* 0x0c */
} ObjectList;

/* constructor: stores two id bytes, then hangs a fresh node on the shared nil node, creating that on first use */
GAME_FN(0x45d420, THISCALL, uint8_t *, ObjectList_ConstructSetBody, (ObjectList *self, uint8_t *high_byte, uint8_t *low_byte)) {
    uint32_t guard = 0;
    self->id_lo = *low_byte;
    self->id_hi = *high_byte;
    self->flag = 0;
    CALL(CritSec_Enter, &guard);
    if (DwordMap_Nil == 0) {
        ObjectListNode *nil = (ObjectListNode *)CALL(Mem_Alloc, sizeof(ObjectListNode));
        nil->nil = NULL;
        nil->uses = 1;
        DwordMap_Nil = (uint32_t)nil;
        nil->next = NULL;
        nil = (ObjectListNode *)DwordMap_Nil;
        nil->prev = NULL;
    }
    ObjectListNode *nil = (ObjectListNode *)DwordMap_Nil;
    ObjectList_NilUsers++;
    ObjectListNode *node = (ObjectListNode *)CALL(Mem_Alloc, sizeof(ObjectListNode));
    node->nil = nil;
    node->uses = 0;
    self->head = node;
    self->count = 0;
    node->next = node;
    self->head->prev = self->head;
    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint8_t *)self;
}

typedef struct Node { struct Node *left, *parent, *right; uint32_t key; } Node;

typedef struct { Node *node; uint32_t added; } InsertPlace;

typedef struct { uint32_t unused; Node *head; uint8_t allow_twins; } Set;

/* std::set::insert: finds the leaf where the key belongs, answers the node that has it now and whether it's new */
GAME_FN(0x45d4f0, THISCALL, InsertPlace *, ObjectSet_Insert, (Set *self, InsertPlace *out, const uint32_t *key)) {
    uint32_t guard, node;
    Node *above = self->head, *at = above->parent, *nil;
    int smaller = 1;

    CALL(CritSec_Enter, &guard);
    nil = (Node *)ObjectSet_Nil;
    while (at != nil) {
        above = at;
        smaller = *key < at->key;
        at = smaller ? at->left : at->right;
    }
    CALL_THIS(AT_CritSec_Leave, &guard);

    if (!self->allow_twins) {
        Node *before = above;
        int first = 0;
        if (smaller) {
            if (above == self->head->left) first = 1;
            else CALL(ObjectSet_PrevNode, &before);
        }
        if (!first && before->key >= *key) {
            out->node = before;
            out->added = 0;
            return out;
        }
    }
    out->node = *(Node **)CALL(ObjectSet_InsertNode, self, &node, at, above, key);
    out->added = 1;
    return out;
}

/* map/set erase(first,last): if the whole non-empty range is erased, clear all nodes and reset the head; otherwise erase one by one */
GAME_FN(0x45d620, THISCALL, uint32_t *, ObjectSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t scratch[2];
    if (self[3] != 0 && first == *(uint32_t *)self[1] && last == self[1]) {
        uint32_t node, next, *head;
        CALL(CritSec_Enter, scratch);
        node = *(uint32_t *)(self[1] + 4);
        CALL(CritSec_Enter, &last);   /* the spent `last` iterator slot serves as the second guard */
        next = node;
        if (node != ObjectSet_Nil) {
            do {
                CALL(ObjectSet_DestroySubtree, self, *(uint32_t *)(next + 8));
                next = *(uint32_t *)next;
                CALL(Mem_Free, node);
                node = next;
            } while (next != ObjectSet_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        *(uint32_t *)(self[1] + 4) = ObjectSet_Nil;
        head = (uint32_t *)self[1];
        self[3] = 0;
        *head = (uint32_t)head;
        head[2] = (uint32_t)head;
        head = (uint32_t *)self[1];
        *out = *head;
        CALL_THIS(AT_CritSec_Leave, scratch);
        return out;
    }
    while (first != last) {
        uint32_t it = first;
        CALL(ObjectSet_NextNode, &first);
        CALL(ObjectSet_EraseNode, self, scratch, it);
    }
    *out = first;
    return out;
}

/* A tree node is five words: left child, parent, right child, one not used here, color (1 black, 0 red).
 * The set's second word is the header node: its parent is the root, its left and right the two ends. */
#define EraseNode_NODE(n) ((uint32_t *)(n))
#define LEFT(n) (EraseNode_NODE(n)[0])
#define PARENT(n) (EraseNode_NODE(n)[1])
#define RIGHT(n) (EraseNode_NODE(n)[2])
#define COLOR(n) (EraseNode_NODE(n)[4])
#define HEAD(set) ((set)[1])
#define EraseNode_NIL (ObjectSet_Nil)

/* lifts x's right child into x's place */
static void EraseNode_RotateLeft(uint32_t *set, uint32_t *x)
{
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *y = EraseNode_NODE(RIGHT(x));
    RIGHT(x) = LEFT(y);
    if (LEFT(y) != EraseNode_NIL) {
        PARENT(LEFT(y)) = (uint32_t)x;
    }
    PARENT(y) = PARENT(x);

    uint32_t *head = EraseNode_NODE(HEAD(set));
    if ((uint32_t)x == PARENT(head)) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = EraseNode_NODE(PARENT(x));
        if ((uint32_t)x == LEFT(parent)) {
            LEFT(parent) = (uint32_t)y;
        } else {
            RIGHT(parent) = (uint32_t)y;
        }
    }
    LEFT(y) = (uint32_t)x;
    PARENT(x) = (uint32_t)y;
    CALL(CritSec_Leave);
}

/* lifts x's left child into x's place */
static void EraseNode_RotateRight(uint32_t *set, uint32_t *x)
{
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *y = EraseNode_NODE(LEFT(x));
    LEFT(x) = RIGHT(y);
    if (RIGHT(y) != EraseNode_NIL) {
        PARENT(RIGHT(y)) = (uint32_t)x;
    }
    PARENT(y) = PARENT(x);

    uint32_t *head = EraseNode_NODE(HEAD(set));
    if ((uint32_t)x == PARENT(head)) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = EraseNode_NODE(PARENT(x));
        if ((uint32_t)x == RIGHT(parent)) {
            RIGHT(parent) = (uint32_t)y;
        } else {
            LEFT(parent) = (uint32_t)y;
        }
    }
    RIGHT(y) = (uint32_t)x;
    PARENT(x) = (uint32_t)y;
    CALL(CritSec_Leave);
}

/* std::set erase of one node: writes the iterator to the next one into result and returns result */
GAME_FN(0x45d750, THISCALL, uint32_t *, ObjectSet_EraseNode, (uint32_t *self, uint32_t *result, uint32_t *it))
{
    uint32_t outer_lock, inner_lock;
    uint32_t *x, *y;

    uint32_t *node = it;
    CALL(ObjectSet_NextNode, &it);
    uint32_t *gone = node;
    CALL(CritSec_Enter, &outer_lock);

    x = EraseNode_NODE(LEFT(node));
    if (x == EraseNode_NODE(EraseNode_NIL)) {
        x = EraseNode_NODE(RIGHT(node));
        goto splice;
    }
    y = EraseNode_NODE(RIGHT(node));
    if (y == EraseNode_NODE(EraseNode_NIL)) {
        goto splice;
    }

    /* two children: the lowest node of the right side takes node's place */
    CALL(CritSec_Enter, &inner_lock);
    uint32_t next = LEFT(y);
    if (next != EraseNode_NIL) {
        do {
            y = EraseNode_NODE(next);
            next = LEFT(y);
        } while (next != EraseNode_NIL);
    }
    CALL(CritSec_Leave);
    x = EraseNode_NODE(RIGHT(y));
    gone = y;
    if (y == node) {
        goto splice;
    }
    PARENT(LEFT(node)) = (uint32_t)y;
    LEFT(y) = LEFT(node);
    if (y == EraseNode_NODE(RIGHT(node))) {
        PARENT(x) = (uint32_t)y;
    } else {
        PARENT(x) = PARENT(y);
        LEFT(PARENT(y)) = (uint32_t)x;
        RIGHT(y) = RIGHT(node);
        PARENT(RIGHT(node)) = (uint32_t)y;
    }
    uint32_t *head = EraseNode_NODE(HEAD(self));
    if (PARENT(head) == (uint32_t)node) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = EraseNode_NODE(PARENT(node));
        if (LEFT(parent) == (uint32_t)node) {
            LEFT(parent) = (uint32_t)y;
        } else {
            RIGHT(parent) = (uint32_t)y;
        }
    }
    gone = node;
    PARENT(y) = PARENT(node);
    uint32_t color = COLOR(node);
    uint32_t other = COLOR(y);
    COLOR(y) = color;
    COLOR(node) = other;
    goto rebalance;

splice:
    /* x takes node's place */
    PARENT(x) = PARENT(gone);
    head = EraseNode_NODE(HEAD(self));
    if (PARENT(head) == (uint32_t)node) {
        PARENT(head) = (uint32_t)x;
    } else {
        uint32_t *parent = EraseNode_NODE(PARENT(node));
        if (LEFT(parent) == (uint32_t)node) {
            LEFT(parent) = (uint32_t)x;
        } else {
            RIGHT(parent) = (uint32_t)x;
        }
    }
    head = EraseNode_NODE(HEAD(self));
    if (LEFT(head) == (uint32_t)node) {
        if (RIGHT(node) == EraseNode_NIL) {
            LEFT(head) = PARENT(node);
        } else {
            y = x;
            CALL(CritSec_Enter, &inner_lock);
            uint32_t next = LEFT(y);
            if (next != EraseNode_NIL) {
                do {
                    y = EraseNode_NODE(next);
                    next = LEFT(y);
                } while (next != EraseNode_NIL);
            }
            CALL(CritSec_Leave);
            LEFT(HEAD(self)) = (uint32_t)y;
        }
    }
    head = EraseNode_NODE(HEAD(self));
    if (RIGHT(head) == (uint32_t)node) {
        if (LEFT(node) == EraseNode_NIL) {
            RIGHT(head) = PARENT(node);
        } else {
            y = x;
            CALL(CritSec_Enter, &inner_lock);
            uint32_t next = RIGHT(y);
            if (next != EraseNode_NIL) {
                do {
                    y = EraseNode_NODE(next);
                    next = RIGHT(y);
                } while (next != EraseNode_NIL);
            }
            CALL(CritSec_Leave);
            RIGHT(HEAD(self)) = (uint32_t)y;
        }
    }

rebalance:
    if (COLOR(gone) == 1) {
        head = EraseNode_NODE(HEAD(self));
        if (x != EraseNode_NODE(PARENT(head))) {
            while (COLOR(x) == 1) {
                uint32_t *parent = EraseNode_NODE(PARENT(x));
                if (x == EraseNode_NODE(LEFT(parent))) {
                    y = EraseNode_NODE(RIGHT(parent));
                    if (COLOR(y) == 0) {
                        COLOR(y) = 1;
                        COLOR(PARENT(x)) = 0;
                        EraseNode_RotateLeft(self, EraseNode_NODE(PARENT(x)));
                        y = EraseNode_NODE(RIGHT(PARENT(x)));
                    }
                    if (COLOR(LEFT(y)) != 1 || COLOR(RIGHT(y)) != 1) {
                        if (COLOR(RIGHT(y)) == 1) {
                            COLOR(LEFT(y)) = 1;
                            COLOR(y) = 0;
                            EraseNode_RotateRight(self, y);
                            y = EraseNode_NODE(RIGHT(PARENT(x)));
                        }
                        COLOR(y) = COLOR(PARENT(x));
                        COLOR(PARENT(x)) = 1;
                        COLOR(RIGHT(y)) = 1;
                        EraseNode_RotateLeft(self, EraseNode_NODE(PARENT(x)));
                        break;
                    }
                } else {
                    y = EraseNode_NODE(LEFT(parent));
                    if (COLOR(y) == 0) {
                        COLOR(y) = 1;
                        COLOR(PARENT(x)) = 0;
                        EraseNode_RotateRight(self, EraseNode_NODE(PARENT(x)));
                        y = EraseNode_NODE(LEFT(PARENT(x)));
                    }
                    if (COLOR(RIGHT(y)) != 1 || COLOR(LEFT(y)) != 1) {
                        if (COLOR(LEFT(y)) == 1) {
                            COLOR(RIGHT(y)) = 1;
                            COLOR(y) = 0;
                            EraseNode_RotateLeft(self, y);
                            y = EraseNode_NODE(LEFT(PARENT(x)));
                        }
                        COLOR(y) = COLOR(PARENT(x));
                        COLOR(PARENT(x)) = 1;
                        COLOR(LEFT(y)) = 1;
                        EraseNode_RotateRight(self, EraseNode_NODE(PARENT(x)));
                        break;
                    }
                }
                COLOR(y) = 0;
                x = EraseNode_NODE(PARENT(x));
                if (x == EraseNode_NODE(PARENT(HEAD(self)))) {
                    break;
                }
            }
        }
        COLOR(x) = 1;
    }
    CALL(Mem_Free, gone);
    self[3] -= 1;
    *result = (uint32_t)it;
    CALL(CritSec_Leave);
    return result;
}

/* a node of the set's red-black tree; ObjectSet_Nil is the shared sentinel */
typedef struct ObjectSetNode {
    struct ObjectSetNode *left;
    struct ObjectSetNode *parent;
    struct ObjectSetNode *right;
    uint32_t key;
    uint32_t color;         /* 0 red, 1 black */
} ObjectSetNode;

/* frees every node of a subtree, recursing into the right child and then walking the left ones */
GAME_FN(0x45dc70, THISCALL, uint32_t, ObjectSet_DestroySubtree, (void *self, ObjectSetNode *node)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    ObjectSetNode *cur = node;
    while (cur != (ObjectSetNode *)ObjectSet_Nil) {
        CALL(ObjectSet_DestroySubtree, self, cur->right);
        ObjectSetNode *next = cur->left;
        CALL(Mem_Free, cur);
        cur = next;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}

/* Nodes of the object set's red-black tree, one uint32_t per field:
 * 0 left child, 1 parent, 2 right child, 3 key (set up by Vector_ConstructDword), 4 color (0 red, 1 black).
 * self[1] is the tree's header node and self[3] the node count; ObjectSet_Nil is the shared sentinel. */
/* one left rotation around node, a step of the rebalancing after an insert */
static void ObjectSet_RotateLeft(uint32_t *self, uint32_t *node) {
    uint32_t guard = 0;
    uint32_t nil = ObjectSet_Nil;
    uint32_t *child;
    (void)nil;
    CALL(CritSec_Enter, &guard);
    child = (uint32_t *)node[2];
    node[2] = child[0];
    if (child[0] != ObjectSet_Nil) ((uint32_t *)child[0])[1] = (uint32_t)node;
    child[1] = node[1];
    if ((uint32_t)node == ((uint32_t *)self[1])[1]) {
        ((uint32_t *)self[1])[1] = (uint32_t)child;
    } else if ((uint32_t)node == ((uint32_t *)node[1])[0]) {
        ((uint32_t *)node[1])[0] = (uint32_t)child;
    } else {
        ((uint32_t *)node[1])[2] = (uint32_t)child;
    }
    child[0] = (uint32_t)node;
    node[1] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, &guard);
}

/* one right rotation around node, the mirror image of the left one */
static void ObjectSet_RotateRight(uint32_t *self, uint32_t *node) {
    uint32_t guard = 0;
    uint32_t *child;
    CALL(CritSec_Enter, &guard);
    child = (uint32_t *)node[0];
    node[0] = child[2];
    if (child[2] != ObjectSet_Nil) ((uint32_t *)child[2])[1] = (uint32_t)node;
    child[1] = node[1];
    if ((uint32_t)node == ((uint32_t *)self[1])[1]) {
        ((uint32_t *)self[1])[1] = (uint32_t)child;
    } else if ((uint32_t)node == ((uint32_t *)node[1])[2]) {
        ((uint32_t *)node[1])[2] = (uint32_t)child;
    } else {
        ((uint32_t *)node[1])[0] = (uint32_t)child;
    }
    child[2] = (uint32_t)node;
    node[1] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, &guard);
}

/* inserts key into the tree, rebalances the red-black structure, and reports the new node in *out */
GAME_FN(0x45dd00, THISCALL, uint32_t *, ObjectSet_InsertNode, (uint32_t *self, uint32_t *out, uint32_t hint, uint32_t *par, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t *node, *cur, *head, *parent, *grandparent, *uncle;
    CALL(CritSec_Enter, &guard);
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)par;
    node[4] = 0;
    node[0] = ObjectSet_Nil;
    node[2] = ObjectSet_Nil;
    CALL(Vector_ConstructDword, node + 3, key);
    self[3] = self[3] + 1;
    if (par == (uint32_t *)self[1] || hint != ObjectSet_Nil || *key < par[3]) {
        par[0] = (uint32_t)node;
        head = (uint32_t *)self[1];
        if (par == head) {
            head[1] = (uint32_t)node;
            ((uint32_t *)self[1])[2] = (uint32_t)node;
        } else if (par == (uint32_t *)head[0]) {
            head[0] = (uint32_t)node;
        }
    } else {
        par[2] = (uint32_t)node;
        head = (uint32_t *)self[1];
        if (par == (uint32_t *)head[2]) head[2] = (uint32_t)node;
    }
    cur = node;
    if (cur != (uint32_t *)((uint32_t *)self[1])[1]) {
        do {
            parent = (uint32_t *)cur[1];
            if (parent[4] != 0) break;
            grandparent = (uint32_t *)parent[1];
            if (parent == (uint32_t *)grandparent[0]) {
                uncle = (uint32_t *)grandparent[2];
                if (uncle[4] == 0) {
                    parent[4] = 1;
                    uncle[4] = 1;
                    ((uint32_t *)((uint32_t *)cur[1])[1])[4] = 0;
                    cur = (uint32_t *)((uint32_t *)cur[1])[1];
                } else {
                    if (cur == (uint32_t *)parent[2]) {
                        cur = parent;
                        ObjectSet_RotateLeft(self, cur);
                    }
                    ((uint32_t *)cur[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)cur[1])[1])[4] = 0;
                    ObjectSet_RotateRight(self, (uint32_t *)((uint32_t *)cur[1])[1]);
                }
            } else {
                uncle = (uint32_t *)grandparent[0];
                if (uncle[4] == 0) {
                    parent[4] = 1;
                    uncle[4] = 1;
                    ((uint32_t *)((uint32_t *)cur[1])[1])[4] = 0;
                    cur = (uint32_t *)((uint32_t *)cur[1])[1];
                } else {
                    if (cur == (uint32_t *)parent[0]) {
                        cur = parent;
                        ObjectSet_RotateRight(self, cur);
                    }
                    ((uint32_t *)cur[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)cur[1])[1])[4] = 0;
                    ObjectSet_RotateLeft(self, (uint32_t *)((uint32_t *)cur[1])[1]);
                }
            }
        } while (cur != (uint32_t *)((uint32_t *)self[1])[1]);
    }
    ((uint32_t *)((uint32_t *)self[1])[1])[4] = 1;
    out[0] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &guard);
    return out;
}

/* a node of the tree the set is built on: left, parent, right */
typedef struct TNode { struct TNode *left, *parent, *right; } TNode;

/* std::map/set iterator increment (_Inc): advance *it to the in-order successor, under the container lock.
 * ObjectSet_Nil is the sentinel node. */
GAME_FN(0x45e000, THISCALL, uint32_t, ObjectSet_NextNode, (uint32_t *it)) {
    uint32_t lock1, lock2;
    CALL(CritSec_Enter, &lock1);
    TNode *nil = (TNode *)ObjectSet_Nil;
    TNode *node = (TNode *)*it;
    if (node->right != nil) {
        /* go to the leftmost node of the right subtree */
        TNode *child = node->right;
        CALL(CritSec_Enter, &lock2);
        TNode *left = child->left;
        nil = (TNode *)ObjectSet_Nil;
        if (left != nil) {
            do {
                child = left;
                left = child->left;
            } while (left != nil);
        }
        CALL_THIS(AT_CritSec_Leave, &lock2);
        *it = (uint32_t)child;
    } else {
        /* climb up while we come from a right child, then step over the parent */
        TNode *p = node->parent;
        if ((TNode *)*it == p->right) {
            do {
                *it = (uint32_t)p;
                p = p->parent;
            } while ((TNode *)*it == p->right);
        }
        if (((TNode *)*it)->right != p) {
            *it = (uint32_t)p;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lock1);
}

/* std::map/set iterator decrement (_Dec): move *it to the in-order predecessor, under the container lock.
 * The flag at +0x10 marks the head node, whose parent is the root and whose right child is the largest entry. */
GAME_FN(0x45e0b0, THISCALL, uint32_t, ObjectSet_PrevNode, (uint32_t **it)) {
    uint32_t lock;

    CALL(CritSec_Enter, &lock);
    uint32_t *node = *it;
    if (FIELD(uint32_t, node, 0x10) == 0
        && (uint32_t *)FIELD(uint32_t, FIELD(uint32_t, node, 4), 4) == node) {
        /* the head node: step back to the largest entry */
        *it = (uint32_t *)FIELD(uint32_t, node, 8);
    } else {
        uint32_t *left = (uint32_t *)FIELD(uint32_t, node, 0);
        uint32_t *nil = (uint32_t *)ObjectSet_Nil;
        if (left != nil) {
            /* the largest entry of the left subtree */
            uint32_t *max = left;
            CALL(CritSec_Enter, &lock);
            uint32_t *right = (uint32_t *)FIELD(uint32_t, max, 8);
            if (right != (uint32_t *)ObjectSet_Nil) {
                nil = (uint32_t *)ObjectSet_Nil;
                do {
                    max = right;
                    right = (uint32_t *)FIELD(uint32_t, right, 8);
                } while (right != nil);
            }
            CALL_THIS(AT_CritSec_Leave, &lock);
            *it = max;
        } else {
            /* no left child: climb up while the node is a left child itself */
            uint32_t *parent = (uint32_t *)FIELD(uint32_t, node, 4);
            if (node == (uint32_t *)FIELD(uint32_t, parent, 0)) {
                do {
                    *it = parent;
                    parent = (uint32_t *)FIELD(uint32_t, parent, 4);
                } while (*it == (uint32_t *)FIELD(uint32_t, parent, 0));
            }
            *it = parent;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}

/* std::map-style lower_bound: the first node whose key (at +0xc) is not less than *key, or the head node */
GAME_FN(0x45e170, THISCALL, uint32_t *, ObjectSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t *result;
    uint32_t *node;
    uint32_t *nil;
    CALL(CritSec_Enter, &guard);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    nil = GAME_VAR(uint32_t *, ADDR(ObjectSet_Nil));
    if (node != nil) {
        uint32_t wanted = *key;
        do {
            if (node[3] < wanted) {
                node = (uint32_t *)node[2];
            } else {
                result = node;
                node = (uint32_t *)node[0];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return result;
}

/* std::map-style upper_bound: the first node whose key (at +0xc) is greater than *key, or the head node */
GAME_FN(0x45e1c0, THISCALL, uint32_t *, ObjectSet_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;

    CALL(CritSec_Enter, &lock);
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)FIELD(uint32_t, head, 4);
    uint32_t *nil = (uint32_t *)ObjectSet_Nil;
    uint32_t *result = head;
    if (node != nil) {
        do {
            if (*key < FIELD(uint32_t, node, 0xc)) {
                result = node;
                node = (uint32_t *)FIELD(uint32_t, node, 0);
            } else {
                node = (uint32_t *)FIELD(uint32_t, node, 8);
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return result;
}

/* one node of the tree: three links, then the stored value and a nil flag */
typedef struct PluginSet_Node {
    struct PluginSet_Node *left;    /* 0x00 */
    struct PluginSet_Node *parent;  /* 0x04 */
    struct PluginSet_Node *right;   /* 0x08 */
    uint8_t value[0x10];            /* 0x0c, not touched here */
    uint32_t is_nil;                /* 0x1c */
} PluginSet_Node;

/* the container: two bytes, a byte, the sentinel head node and the node count */
typedef struct PluginSet_Tree {
    uint8_t first;              /* 0x00, taken from *b */
    uint8_t second;             /* 0x01, taken from *a */
    uint8_t pad[2];
    PluginSet_Node *head;       /* 0x04 */
    uint8_t byte8;              /* 0x08 */
    uint8_t pad2[3];
    uint32_t size;              /* 0x0c */
} PluginSet_Tree;

/* Constructs a tree/map container: stores two bytes, allocates a sentinel head node (creating the shared nil node on first use) */
GAME_FN(0x48ec60, THISCALL, uint8_t *, PluginSet_Construct, (PluginSet_Tree *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard = 0;
    PluginSet_Node *nil;
    PluginSet_Node *node;

    self->first = *b;
    self->second = *a;
    self->byte8 = 0;

    CALL(CritSec_Enter, &guard);
    if (PluginSet_Nil == 0) {
        nil = (PluginSet_Node *)CALL(Mem_Alloc, 0x20);
        nil->parent = NULL;
        nil->is_nil = 1;
        PluginSet_Nil = (uint32_t)nil;
        nil->left = NULL;
        nil = (PluginSet_Node *)PluginSet_Nil;
        nil->right = NULL;
    }
    PluginSet_NilUsers += 1;
    nil = (PluginSet_Node *)PluginSet_Nil;

    node = (PluginSet_Node *)CALL(Mem_Alloc, 0x20);
    node->parent = nil;
    node->is_nil = 0;
    self->head = node;
    self->size = 0;
    node->left = node;
    node = self->head;
    node->right = node;

    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint8_t *)self;
}

/* Looks up a key in a locked tree, inserting it when absent; returns the node and an inserted flag in out[0..1]. */
typedef struct Insert_TreeNode Insert_TreeNode;

struct Insert_TreeNode {
    uint32_t left;       /* 0x00 */
    uint32_t field_04;   /* 0x04 */
    uint32_t right;      /* 0x08 */
    uint32_t key;        /* 0x0c */
};
_Static_assert(offsetof(Insert_TreeNode, left) == 0 && offsetof(Insert_TreeNode, right) == 8 && offsetof(Insert_TreeNode, key) == 0xc, "TreeNode");

typedef struct MapHeader MapHeader;

struct MapHeader {
    uint32_t first;      /* 0x00 */
    uint32_t root;       /* 0x04 */
};
_Static_assert(offsetof(MapHeader, first) == 0 && offsetof(MapHeader, root) == 4, "MapHeader");

typedef struct MapHolder MapHolder;

struct MapHolder {
    uint32_t field_00;   /* 0x00 */
    MapHeader *map;      /* 0x04 */
    uint8_t forceInsert; /* 0x08 */
};
_Static_assert(offsetof(MapHolder, map) == 4 && offsetof(MapHolder, forceInsert) == 8, "MapHolder");

GAME_FN(0x48edd0, THISCALL, uint32_t, PluginSet_Insert, (MapHolder *self, uint32_t *out, uint32_t key))
{
    MapHeader *map = self->map;
    uint32_t lock;
    uint8_t went_left = 1;
    uint32_t cur = map->root;
    uint32_t last = (uint32_t)map;
    uint32_t it, flag;

    CALL(CritSec_Enter, &lock);
    uint32_t k = *(volatile uint32_t *)&key;

    while (cur != PluginSet_Nil) {
        last = cur;
        went_left = (uint8_t)CALL(Module_IsPathBefore, k, &((Insert_TreeNode *)cur)->key);
        if (went_left)
            cur = ((Insert_TreeNode *)cur)->left;
        else
            cur = ((Insert_TreeNode *)cur)->right;
    }

    CALL_THIS(AT_CritSec_Leave, &lock);

    int do_insert = 1;
    if (self->forceInsert == 0) {
        it = last;
        if (went_left == 0 || last != self->map->first) {
            if (went_left != 0)
                CALL(Previous_0x48f9c0, &it);
            do_insert = (uint8_t)CALL(Module_IsPathBefore, &((Insert_TreeNode *)it)->key, k) != 0;
        }
    }

    uint32_t node;
    if (do_insert) {
        node = *(uint32_t *)CALL(PluginSet_InsertNode, self, &key, cur, last, k);
        *(uint8_t *)&flag = 1;
    } else {
        node = it;
        *(uint8_t *)&flag = 0;
    }
    out[0] = node;
    out[1] = flag;
    return (uint32_t)out;
}

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases node by node */
GAME_FN(0x48ef30, THISCALL, uint32_t *, PluginSet_EraseRange, (uint8_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    uint32_t lock1 = 0, lock2 = 0;
    uint32_t erased = 0;
    uint32_t *head = FIELD(uint32_t *, self, 4);
    if (FIELD(uint32_t, self, 0xc) != 0 && first == (uint32_t *)head[0] && last == head) {
        uint32_t *node, *next;
        /* empty lock objects, only their addresses are passed */
        CALL(CritSec_Enter, &lock1);
        node = (uint32_t *)head[1];
        CALL(CritSec_Enter, &lock2);
        if ((uint32_t)node != PluginSet_Nil) {
            do {
                CALL(EraseAll_0x48f620, self, node[2]);
                next = (uint32_t *)node[0];
                CALL_THIS(*(uint32_t *)node[3], (uint32_t)(node + 3), 0);
                CALL(Mem_Free, node);
                node = next;
            } while ((uint32_t)next != PluginSet_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &lock2);
        head = FIELD(uint32_t *, self, 4);
        head[1] = PluginSet_Nil;
        head = FIELD(uint32_t *, self, 4);
        FIELD(uint32_t, self, 0xc) = 0;
        head = FIELD(uint32_t *, self, 4);
        head[0] = (uint32_t)head;
        head = FIELD(uint32_t *, self, 4);
        head[2] = (uint32_t)head;
        head = FIELD(uint32_t *, self, 4);
        *out = head[0];
        CALL_THIS(AT_CritSec_Leave, &lock1);
        return out;
    }
    while (first != last) {
        uint32_t *node = first;
        CALL(Next_0x48f070, &first);
        CALL(Erase_0x48f120, self, &erased, node);
    }
    *out = (uint32_t)first;
    return out;
}

typedef struct InsertNode_Node InsertNode_Node;

typedef struct InsertNode_Tree InsertNode_Tree;

struct InsertNode_Node {
    InsertNode_Node *left;            /* 0x00 */
    InsertNode_Node *parent;          /* 0x04 */
    InsertNode_Node *right;           /* 0x08 */
    uint8_t value[0x10];   /* 0x0c */
    uint32_t color;        /* 0x1c */
};
_Static_assert(offsetof(InsertNode_Node, left) == 0x00 && offsetof(InsertNode_Node, parent) == 0x04 &&
               offsetof(InsertNode_Node, right) == 0x08 && offsetof(InsertNode_Node, value) == 0x0c &&
               offsetof(InsertNode_Node, color) == 0x1c && sizeof(InsertNode_Node) == 0x20, "Node");

struct InsertNode_Tree {
    uint8_t pad0[4];       /* 0x00 */
    InsertNode_Node *header;          /* 0x04 */
    uint8_t pad1[4];       /* 0x08 */
    uint32_t count;        /* 0x0c */
};
_Static_assert(offsetof(InsertNode_Tree, header) == 0x04 && offsetof(InsertNode_Tree, count) == 0x0c, "Tree");

enum { NODE_RED = 0, NODE_BLACK = 1 };

static InsertNode_Node *Tree_NilNode(void) {
    return (InsertNode_Node *)(uintptr_t)PluginSet_Nil;
}

/* Inserts a module reference into the path-sorted red-black tree and rebalances it. */
GAME_FN(0x48f6b0, THISCALL, void *, PluginSet_InsertNode,
        (InsertNode_Tree *self, InsertNode_Node **out, InsertNode_Node *hint, InsertNode_Node *parent, void *value)) {
    uint32_t insert_lock;
    uint32_t left_parent_lock;
    uint32_t left_grandparent_lock;
    uint32_t right_parent_lock;
    uint32_t right_grandparent_lock;

    CALL(CritSec_Enter, &insert_lock);

    InsertNode_Node *node = (InsertNode_Node *)(uintptr_t)CALL(Mem_Alloc, sizeof(InsertNode_Node));
    node->parent = parent;
    node->color = NODE_RED;
    node->left = Tree_NilNode();
    node->right = Tree_NilNode();
    CALL(SharedRef_CopyModule, (void *)&node->value, value);

    self->count = self->count + 1;

    InsertNode_Node *header = self->header;
    if (parent != header && hint == Tree_NilNode()) {
        if ((uint8_t)CALL(Module_IsPathBefore, value, (void *)&parent->value) == 0) {
            parent->right = node;
            header = self->header;
            if (parent == header->right) {
                header->right = node;
            }
            goto inserted;
        }
    }

    parent->left = node;
    header = self->header;
    if (parent == header) {
        header->parent = node;
        header->right = node;
    } else if (parent == header->left) {
        header->left = node;
    }

inserted: ;
    InsertNode_Node *current = node;
    while (current != self->header->parent) {
        InsertNode_Node *parent = current->parent;
        if (parent->color != NODE_RED) {
            break;
        }

        InsertNode_Node *grandparent = parent->parent;
        if (parent == grandparent->left) {
            InsertNode_Node *uncle = grandparent->right;
            if (uncle->color == NODE_RED) {
                parent->color = NODE_BLACK;
                uncle->color = NODE_BLACK;
                grandparent->color = NODE_RED;
                current = grandparent;
            } else {
                if (current == parent->right) {
                    current = parent;
                    CALL(CritSec_Enter, &left_parent_lock);

                    InsertNode_Node *pivot = current;
                    InsertNode_Node *child = pivot->right;
                    pivot->right = child->left;
                    if (child->left != Tree_NilNode()) {
                        child->left->parent = pivot;
                    }
                    child->parent = pivot->parent;

                    InsertNode_Node *rotation_header = self->header;
                    if (pivot == rotation_header->parent) {
                        rotation_header->parent = child;
                    } else {
                        InsertNode_Node *above = pivot->parent;
                        if (pivot == above->left) {
                            above->left = child;
                        } else {
                            above->right = child;
                        }
                    }

                    child->left = pivot;
                    pivot->parent = child;

                    CALL_THIS(AT_CritSec_Leave, &left_parent_lock);
                }

                InsertNode_Node *parent_to_black = current->parent;
                parent_to_black->color = NODE_BLACK;
                InsertNode_Node *parent_again = current->parent;
                InsertNode_Node *grandparent_to_red = parent_again->parent;
                grandparent_to_red->color = NODE_RED;

                InsertNode_Node *pivot = current->parent->parent;
                CALL(CritSec_Enter, &left_grandparent_lock);

                InsertNode_Node *child = pivot->left;
                pivot->left = child->right;
                if (child->right != Tree_NilNode()) {
                    child->right->parent = pivot;
                }
                child->parent = pivot->parent;

                InsertNode_Node *rotation_header = self->header;
                if (pivot == rotation_header->parent) {
                    rotation_header->parent = child;
                } else {
                    InsertNode_Node *above = pivot->parent;
                    if (pivot == above->right) {
                        above->right = child;
                    } else {
                        above->left = child;
                    }
                }

                child->right = pivot;
                pivot->parent = child;

                CALL_THIS(AT_CritSec_Leave, &left_grandparent_lock);
            }
        } else {
            InsertNode_Node *uncle = grandparent->left;
            if (uncle->color == NODE_RED) {
                parent->color = NODE_BLACK;
                uncle->color = NODE_BLACK;
                grandparent->color = NODE_RED;
                current = grandparent;
            } else {
                if (current == parent->left) {
                    current = parent;
                    CALL(CritSec_Enter, &right_parent_lock);

                    InsertNode_Node *pivot = current;
                    InsertNode_Node *child = pivot->left;
                    pivot->left = child->right;
                    if (child->right != Tree_NilNode()) {
                        child->right->parent = pivot;
                    }
                    child->parent = pivot->parent;

                    InsertNode_Node *rotation_header = self->header;
                    if (pivot == rotation_header->parent) {
                        rotation_header->parent = child;
                    } else {
                        InsertNode_Node *above = pivot->parent;
                        if (pivot == above->right) {
                            above->right = child;
                        } else {
                            above->left = child;
                        }
                    }

                    child->right = pivot;
                    pivot->parent = child;

                    CALL_THIS(AT_CritSec_Leave, &right_parent_lock);
                }

                InsertNode_Node *parent_to_black = current->parent;
                parent_to_black->color = NODE_BLACK;
                InsertNode_Node *parent_again = current->parent;
                InsertNode_Node *grandparent_to_red = parent_again->parent;
                grandparent_to_red->color = NODE_RED;

                InsertNode_Node *pivot = current->parent->parent;
                CALL(CritSec_Enter, &right_grandparent_lock);

                InsertNode_Node *child = pivot->right;
                pivot->right = child->left;
                if (child->left != Tree_NilNode()) {
                    child->left->parent = pivot;
                }
                child->parent = pivot->parent;

                InsertNode_Node *rotation_header = self->header;
                if (pivot == rotation_header->parent) {
                    rotation_header->parent = child;
                } else {
                    InsertNode_Node *above = pivot->parent;
                    if (pivot == above->left) {
                        above->left = child;
                    } else {
                        above->right = child;
                    }
                }

                child->left = pivot;
                pivot->parent = child;

                CALL_THIS(AT_CritSec_Leave, &right_grandparent_lock);
            }
        }
    }

    header = self->header;
    InsertNode_Node *root = header->parent;
    root->color = NODE_BLACK;
    *out = node;

    CALL_THIS(AT_CritSec_Leave, &insert_lock);
    return out;
}

/* std::set-style unique insert: finds the insert position for *key and returns pair<iterator,bool> through out */
GAME_FN(0x4957f0, THISCALL, void, ComMap_Insert, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *hdr = (uint32_t *)self[1];
    uint32_t *pos = (uint32_t *)hdr[1];     /* node being looked at, nil when the search ends */
    uint32_t *parent = hdr;                 /* node the new key would hang under */
    int before_parent = 1;                  /* the key sorts before *parent */
    uint32_t nil;
    uint32_t new_key;
    uint32_t it;
    uint32_t *node;

    CALL(CritSec_Enter, &lock);
    nil = ComMap_Nil;
    if ((uint32_t)pos != nil) {
        new_key = *key;
        do {
            parent = pos;
            before_parent = new_key < parent[3];
            pos = (uint32_t *)(before_parent ? parent[0] : parent[2]);
        } while ((uint32_t)pos != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (FIELD(uint8_t, self, 8) != 0) {
        node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
        out[0] = *node;
        out[1] = 1;
        return;
    }
    it = (uint32_t)parent;
    if (before_parent) {
        if (parent == *(uint32_t **)self[1]) {
            node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
            out[0] = *node;
            out[1] = 1;
            return;
        }
        CALL(Previous_0x4963a0, &it);
    }
    if (((uint32_t *)it)[3] < *key) {
        node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
        out[0] = *node;
        out[1] = 1;
        return;
    }
    out[0] = it;
    out[1] = 0;
}

/* one node of the map's red-black tree, as four-byte slots:
 * 0 left, 1 parent, 2 right, 5 color (0 = red, 1 = black) */
typedef uint32_t *MapNode;

#define MAPNIL ((MapNode)ComMap_Nil)

/* rotate the subtree at x one step to the left, under the map's critical section */
static void Map_Lrot(MapNode head, MapNode x) {
    uint32_t lk;
    MapNode y;
    CALL(CritSec_Enter, &lk);
    y = (MapNode)x[2];
    x[2] = y[0];
    if ((MapNode)y[0] != MAPNIL) ((MapNode)y[0])[1] = (uint32_t)x;
    y[1] = x[1];
    if (x == (MapNode)head[1]) head[1] = (uint32_t)y;
    else if (x == (MapNode)((MapNode)x[1])[0]) ((MapNode)x[1])[0] = (uint32_t)y;
    else ((MapNode)x[1])[2] = (uint32_t)y;
    y[0] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* the same one step to the right */
static void Map_Rrot(MapNode head, MapNode x) {
    uint32_t lk;
    MapNode y;
    CALL(CritSec_Enter, &lk);
    y = (MapNode)x[0];
    x[0] = y[2];
    if ((MapNode)y[2] != MAPNIL) ((MapNode)y[2])[1] = (uint32_t)x;
    y[1] = x[1];
    if (x == (MapNode)head[1]) head[1] = (uint32_t)y;
    else if (x == (MapNode)((MapNode)x[1])[2]) ((MapNode)x[1])[2] = (uint32_t)y;
    else ((MapNode)x[1])[0] = (uint32_t)y;
    y[2] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* red-black tree map erase(iterator): unlinks node, rebalances, frees it, returns next iterator via out.
 * x, y, z as in the classic algorithm: z is the node freed, x the child that takes its place,
 * y the successor spliced into z's position (and the sibling while repairing the colors) */
GAME_FN(0x495920, THISCALL, uint32_t *, ComMap_Erase, (uint32_t *self, uint32_t *out, uint32_t it)) {
    uint32_t lk0, lk1;
    MapNode z = (MapNode)it;
    MapNode head = (MapNode)self[1];
    MapNode x, y = 0;
    int both = 0;

    CALL(ComMap_NextNode, &it);
    CALL(CritSec_Enter, &lk0);

    if ((MapNode)z[0] == MAPNIL) {
        x = (MapNode)z[2];
    } else if ((MapNode)z[2] == MAPNIL) {
        x = (MapNode)z[0];
    } else {
        y = (MapNode)z[2];
        CALL(CritSec_Enter, &lk1);
        while ((MapNode)y[0] != MAPNIL) y = (MapNode)y[0];
        CALL_THIS(AT_CritSec_Leave, &lk1);
        x = (MapNode)y[2];
        both = 1;
    }

    if (both && y != z) {
        uint32_t color;
        ((MapNode)z[0])[1] = (uint32_t)y;
        y[0] = z[0];
        if (y == (MapNode)z[2]) {
            x[1] = (uint32_t)y;
        } else {
            x[1] = y[1];
            ((MapNode)y[1])[0] = (uint32_t)x;
            y[2] = z[2];
            ((MapNode)z[2])[1] = (uint32_t)y;
        }
        if ((MapNode)head[1] == z) {
            head[1] = (uint32_t)y;
        } else {
            MapNode parent = (MapNode)z[1];
            if ((MapNode)parent[0] == z) parent[0] = (uint32_t)y;
            else parent[2] = (uint32_t)y;
        }
        y[1] = z[1];
        color = y[5]; y[5] = z[5]; z[5] = color;
    } else {
        x[1] = z[1];
        if ((MapNode)head[1] == z) {
            head[1] = (uint32_t)x;
        } else {
            MapNode parent = (MapNode)z[1];
            if ((MapNode)parent[0] == z) parent[0] = (uint32_t)x;
            else parent[2] = (uint32_t)x;
        }
        if ((MapNode)head[0] == z) {
            if ((MapNode)z[2] == MAPNIL) {
                head[0] = z[1];
            } else {
                MapNode leftmost = x;
                CALL(CritSec_Enter, &lk1);
                while ((MapNode)leftmost[0] != MAPNIL) leftmost = (MapNode)leftmost[0];
                CALL_THIS(AT_CritSec_Leave, &lk1);
                head[0] = (uint32_t)leftmost;
            }
        }
        if ((MapNode)head[2] == z) {
            if ((MapNode)z[0] == MAPNIL) {
                head[2] = z[1];
            } else {
                MapNode rightmost = x;
                CALL(CritSec_Enter, &lk1);
                while ((MapNode)rightmost[2] != MAPNIL) rightmost = (MapNode)rightmost[2];
                CALL_THIS(AT_CritSec_Leave, &lk1);
                head[2] = (uint32_t)rightmost;
            }
        }
    }

    /* z was black: repairing now, since a missing black node breaks the balance */
    if (z[5] == 1) {
        while (x != (MapNode)head[1] && x[5] == 1) {
            MapNode parent = (MapNode)x[1];
            if (x == (MapNode)parent[0]) {
                y = (MapNode)parent[2];
                if (y[5] == 0) {
                    y[5] = 1;
                    ((MapNode)x[1])[5] = 0;
                    Map_Lrot(head, (MapNode)x[1]);
                    y = (MapNode)((MapNode)x[1])[2];
                }
                if (((MapNode)y[0])[5] == 1 && ((MapNode)y[2])[5] == 1) {
                    y[5] = 0;
                    x = (MapNode)x[1];
                } else {
                    if (((MapNode)y[2])[5] == 1) {
                        ((MapNode)y[0])[5] = 1;
                        y[5] = 0;
                        Map_Rrot(head, y);
                        y = (MapNode)((MapNode)x[1])[2];
                    }
                    y[5] = ((MapNode)x[1])[5];
                    ((MapNode)x[1])[5] = 1;
                    ((MapNode)y[2])[5] = 1;
                    Map_Lrot(head, (MapNode)x[1]);
                    break;
                }
            } else {
                y = (MapNode)parent[0];
                if (y[5] == 0) {
                    y[5] = 1;
                    ((MapNode)x[1])[5] = 0;
                    Map_Rrot(head, (MapNode)x[1]);
                    y = (MapNode)((MapNode)x[1])[0];
                }
                if (((MapNode)y[2])[5] == 1 && ((MapNode)y[0])[5] == 1) {
                    y[5] = 0;
                    x = (MapNode)x[1];
                } else {
                    if (((MapNode)y[0])[5] == 1) {
                        ((MapNode)y[2])[5] = 1;
                        y[5] = 0;
                        Map_Lrot(head, y);
                        y = (MapNode)((MapNode)x[1])[0];
                    }
                    y[5] = ((MapNode)x[1])[5];
                    ((MapNode)x[1])[5] = 1;
                    ((MapNode)y[0])[5] = 1;
                    Map_Rrot(head, (MapNode)x[1]);
                    break;
                }
            }
        }
        x[5] = 1;
    }

    CALL(Mem_Free, z);
    self[3] = self[3] - 1;
    *out = it;
    CALL_THIS(AT_CritSec_Leave, &lk0);
    return out;
}

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases one by one */
typedef struct ComMap_Node ComMap_Node;

/* the tree's header node, the container keeps a pointer to it and ends the range with it */
typedef struct ComMap_Head {
    ComMap_Node *first;
    ComMap_Node *root;
    ComMap_Node *last;
} ComMap_Head;

struct ComMap_Node {
    ComMap_Node *next;
    uint32_t unused04;
    uint32_t value;
};

typedef struct ComMap {
    uint32_t vtbl;
    ComMap_Head *head;
    uint32_t unused08;
    uint32_t size;
} ComMap;

GAME_FN(0x495e40, THISCALL, uint32_t *, ComMap_EraseRange, (ComMap *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint8_t lock[4];
    uint8_t tree_lock[4];
    uint32_t tmp[2];

    if (self->size != 0 && first == (uint32_t)self->head->first && last == (uint32_t)self->head) {
        CALL(CritSec_Enter, lock);
        ComMap_Node *node = self->head->root;
        CALL(CritSec_Enter, tree_lock);
        while (node != (ComMap_Node *)ComMap_Nil) {
            CALL(ComMap_DestroyNodes, self, node->value);
            ComMap_Node *next = node->next;
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, tree_lock);
        self->head->root = (ComMap_Node *)ComMap_Nil;
        self->size = 0;
        self->head->first = (ComMap_Node *)self->head;
        self->head->last = (ComMap_Node *)self->head;
        *out = (uint32_t)self->head->first;
        CALL_THIS(AT_CritSec_Leave, lock);
        return out;
    }

    while (first != last) {
        uint32_t node = first;
        CALL(ComMap_NextNode, &first);
        CALL(ComMap_Erase, self, tmp, node);
    }
    *out = first;
    return out;
}

/* lookup in a tree-like container: writes the found node, or the end node this->4, into *out */
GAME_FN(0x495f70, THISCALL, uint32_t, ComMap_Find, (uint32_t map, uint32_t *out, uint32_t *key)) {
    uint32_t node = CALL(ComMap_LowerBound, map, key);
    uint32_t end = FIELD(uint32_t, map, 4);

    if (node != end && *key >= FIELD(uint32_t, node, 0xc)) {
        *out = node;
        return (uint32_t)out;
    }
    *out = end;
    return (uint32_t)out;
}

typedef struct DestroyNodes_TreeNode DestroyNodes_TreeNode;

struct DestroyNodes_TreeNode {
    DestroyNodes_TreeNode *next;   /* 0x00 */
    uint32_t field_04; /* 0x04 */
    DestroyNodes_TreeNode *child;  /* 0x08 */
};
_Static_assert(offsetof(DestroyNodes_TreeNode, next) == 0 && offsetof(DestroyNodes_TreeNode, child) == 8, "TreeNode");

/* recursively destroys a tree node list, stopping at the global sentinel */
GAME_FN(0x495fc0, THISCALL, uint32_t, ComMap_DestroyNodes, (void *self, DestroyNodes_TreeNode *node)) {
    uint32_t lock = (uint32_t)self;

    CALL(CritSec_Enter, (uint32_t)&lock);

    while (node != (DestroyNodes_TreeNode *)ComMap_Nil) {
        DestroyNodes_TreeNode *current = node;
        CALL(ComMap_DestroyNodes, self, current->child);
        DestroyNodes_TreeNode *next = current->next;
        CALL(Mem_Free, current);
        node = next;
    }

    return CALL_THIS(AT_CritSec_Leave, (uint32_t)&lock);
}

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

/* std::map-style lower_bound on a red-black tree, keyed by the uint32 at node+0xc, guarded by a stack lock.
 * Walking from the root: node[0] is the left child, node[2] the right, node[3] the key. */
GAME_FN(0x496350, THISCALL, uint32_t *, ComMap_LowerBound, (uint32_t *tree, uint32_t *key)) {
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *match = (uint32_t *)tree[1];   /* the head; its parent, the root, is the search start */
    uint32_t *node = (uint32_t *)match[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(ComMap_Nil));
    while (node != nil) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            match = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}

/* std::map iterator ++: step to the in-order successor tree node. A node is {left, parent, right};
 * the nil sentinel is ComMap_Nil, and the iterator holds the guard while it touches the tree */
struct NextNode_MapNode {
    uint32_t left;      /* 0x00 */
    uint32_t parent;    /* 0x04 */
    uint32_t right;     /* 0x08 */
};

GAME_FN(0x496460, THISCALL, uint32_t, ComMap_NextNode, (uint32_t *self)) {
    uint32_t guardA, guardB;
    struct NextNode_MapNode *node, *parent, *right, *left;

    CALL(CritSec_Enter, &guardB);
    node = (struct NextNode_MapNode *)*self;
    if (node->right == ComMap_Nil) {
        parent = (struct NextNode_MapNode *)node->parent;
        if (node == (struct NextNode_MapNode *)parent->right) {
            do {
                node = parent;
                *self = (uint32_t)parent;
                parent = (struct NextNode_MapNode *)parent->parent;
            } while (node == (struct NextNode_MapNode *)parent->right);
        }
        if (node->right != (uint32_t)parent)
            *self = (uint32_t)parent;
    } else {
        right = (struct NextNode_MapNode *)node->right;
        CALL(CritSec_Enter, &guardA);
        left = (struct NextNode_MapNode *)right->left;
        if (left != (struct NextNode_MapNode *)ComMap_Nil) {
            do {
                right = left;
                left = (struct NextNode_MapNode *)left->left;
            } while (left != (struct NextNode_MapNode *)ComMap_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &guardA);
        *self = (uint32_t)right;
    }
    return CALL_THIS(AT_CritSec_Leave, &guardB);
}

/* copies a 2-dword value (e.g. a point) from src to dst if dst is non-null */
GAME_FN(0x496510, CDECLCALL, void, ComMap_CopyPair, (uint32_t *dst, uint32_t *src)) {
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
}

/* constructor: stores two bytes, then allocates a sentinel node (created once, global) and a self-linked node */
GAME_FN(0x4ac2d0, THISCALL, uint32_t, SurfaceSet_Construct, (SurfaceSet *self, uint8_t *less_src, uint8_t *alloc_src)) {
    uint32_t lock = (uint32_t)alloc_src;

    self->alloc = *alloc_src;
    self->less = *less_src;
    self->multi = 0;
    CALL(CritSec_Enter, &lock);
    if (!Surface_RegistryNil) {
        uint32_t *empty_node = (uint32_t *)CALL(Mem_Alloc, 0x14);
        empty_node[1] = 0;
        empty_node[4] = 1;
        Surface_RegistryNil = (uint32_t)empty_node;
        empty_node[0] = 0;
        empty_node = (uint32_t *)Surface_RegistryNil;
        empty_node[2] = 0;
    }
    Surface_RegistryNilUsers++;
    uint32_t sentinel = Surface_RegistryNil;
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = sentinel;
    node[4] = 0;
    self->head = (uint32_t)node;
    self->count = 0;
    node[0] = (uint32_t)node;
    node = (uint32_t *)self->head;
    node[2] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return (uint32_t)self;
}

/* tree lookup/insertion returning a node and an insertion flag into out[0..1] */
typedef struct SurfaceNode SurfaceNode;

struct SurfaceNode {
    uint32_t left;   /* 0x00 */
    uint32_t parent; /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t key;    /* 0x0c */
};
_Static_assert(offsetof(SurfaceNode, left) == 0 && offsetof(SurfaceNode, right) == 8 &&
               offsetof(SurfaceNode, key) == 0xc, "SurfaceNode");

typedef struct Insert_MapHeader Insert_MapHeader;

struct Insert_MapHeader {
    uint32_t minNode; /* 0x00 */
    uint32_t root;    /* 0x04 */
};
_Static_assert(offsetof(Insert_MapHeader, minNode) == 0 && offsetof(Insert_MapHeader, root) == 4, "MapHeader");

GAME_FN(0x4ac3a0, THISCALL, uint32_t *, SurfaceSet_Insert,
        (SurfaceSet *self, uint32_t *out, uint32_t *key))
{
    uint32_t lock = ORIG_STACK(uint32_t, 0x14);
    uint32_t header = self->head;
    uint32_t candidate = header;
    uint32_t node = ((Insert_MapHeader *)header)->root;
    uint32_t keySlot = (uint32_t)key;
    uint32_t keyValue = 0;
    uint8_t less = 1;
    uint32_t sentinel;

    (void)CALL(CritSec_Enter, (uint32_t)&lock);

    sentinel = Surface_RegistryNil;
    if (node != sentinel) {
        keyValue = *(uint32_t *)key;
        do {
            uint32_t nodeKey = ((SurfaceNode *)node)->key;
            candidate = node;
            less = (uint8_t)(keyValue < nodeKey);
            if (less)
                node = ((SurfaceNode *)node)->left;
            else
                node = ((SurfaceNode *)node)->right;
        } while (node != sentinel);
    }

    (void)CALL_THIS(AT_CritSec_Leave, (uint32_t)&lock);

    if (self->multi != 0) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                          candidate, (uint32_t)key);
        out[0] = *(uint32_t *)r;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t cur = candidate;
    uint32_t nodeSlot = cur;
    if (less) {
        if (candidate == ((Insert_MapHeader *)self->head)->minNode) {
            uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                              candidate, (uint32_t)key);
            uint32_t nodeVal = *(uint32_t *)r;
            uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
            out[0] = nodeVal;
            out[1] = flag;
            return out;
        }
        (void)CALL(SurfaceSet_IterPrev, (uint32_t)&nodeSlot);
        cur = nodeSlot;
    }

    uint32_t curKey = ((SurfaceNode *)cur)->key;
    uint32_t keyNow = *(uint32_t *)key;
    if (curKey < keyNow) {
        uint32_t r = CALL(SurfaceSet_InsertNode, (uint32_t)self, (uint32_t)&keySlot, node,
                          candidate, (uint32_t)key);
        out[0] = *(uint32_t *)r;
        out[1] = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u) | 1u;
        return out;
    }

    uint32_t flag = (ORIG_STACK(uint32_t, 0x18) & 0xffffff00u);
    out[0] = cur;
    out[1] = flag;
    return out;
}

/* std::map/set-style erase(first, last): clears the whole tree when the range is begin..end, else erases one node at a time */
GAME_FN(0x4ac4d0, THISCALL, uint32_t *, SurfaceSet_EraseRange, (uint32_t *self, uint32_t *result, uint32_t first, uint32_t last)) {
    uint32_t lock, unused;
    uint32_t *head = (uint32_t *)self[1];
    if (self[3] != 0 && first == head[0] && last == (uint32_t)head) {
        uint32_t node, next;
        CALL(CritSec_Enter, &lock);
        node = ((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        if (node != Surface_RegistryNil) {
            do {
                CALL(SurfaceSet_EraseSubtree, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL(Mem_Free, node);
                node = next;
            } while (next != Surface_RegistryNil);
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = Surface_RegistryNil;
        head = (uint32_t *)self[1];
        self[3] = 0;
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        head = (uint32_t *)self[1];
        *result = head[0];
        CALL_THIS(AT_CritSec_Leave, &lock);
        return result;
    }
    while (first != last) {
        uint32_t old = first;
        CALL(SurfaceSet_IterNext, &first);
        CALL(SurfaceSet_Erase, self, &unused, old);
    }
    *result = first;
    return result;
}

/* one node of the registry's tree (node: left 0, parent 4, right 8) */
/* the tree's shared empty node */
#define REGISTRY_NIL GAME_VAR(TreeNode *, ADDR(Surface_RegistryNil))

/* red-black tree iterator operator++ (std::set/map style) */
GAME_FN(0x4ac600, THISCALL, uint32_t, SurfaceSet_IterNext, (TreeNode **iterator)) {
    uint32_t outer_lock = 0, inner_lock = 0;
    TreeNode *node, *next;
    CALL(CritSec_Enter, &outer_lock);
    node = *iterator;
    next = node->right;
    if (next == REGISTRY_NIL) {
        TreeNode *parent = node->parent;
        if (*iterator == parent->right) {
            *iterator = parent;
            parent = parent->parent;
            while (*iterator == parent->right) {
                *iterator = parent;
                parent = parent->parent;
            }
        }
        if ((*iterator)->right != parent) {
            *iterator = parent;
        }
    } else {
        TreeNode *left;
        CALL(CritSec_Enter, &inner_lock);
        left = next->left;
        if (left != REGISTRY_NIL) {
            do {
                next = left;
                left = next->left;
            } while (left != REGISTRY_NIL);
        }
        CALL_THIS(AT_CritSec_Leave, &inner_lock);
        *iterator = next;
    }
    return CALL_THIS(AT_CritSec_Leave, &outer_lock);
}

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

/* recursively frees every node of a tree/map subtree; guards the set with a critical section kept on the stack */
GAME_FN(0x4acbd0, THISCALL, uint32_t, SurfaceSet_EraseSubtree, (uint32_t this_, uint32_t *node)) {
    uint32_t *guard = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t *next;

    *guard = this_;
    CALL(CritSec_Enter, guard);
    if (node != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil))) {
        do {
            CALL(SurfaceSet_EraseSubtree, this_, node[2]);   /* node[0] and node[2] are the two child links */
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        } while (next != GAME_VAR(uint32_t *, ADDR(Surface_RegistryNil)));
    }
    return CALL_THIS(AT_CritSec_Leave, guard);
}

typedef struct InsertNode_TreeNode InsertNode_TreeNode;

typedef struct TreeObj TreeObj;

struct InsertNode_TreeNode {
    InsertNode_TreeNode *left;   /* 0x00 */
    InsertNode_TreeNode *parent; /* 0x04 */
    InsertNode_TreeNode *right;  /* 0x08 */
    uint32_t value;   /* 0x0c */
    uint32_t color;   /* 0x10 */
};
_Static_assert(offsetof(InsertNode_TreeNode, left) == 0x00 && offsetof(InsertNode_TreeNode, parent) == 0x04 &&
               offsetof(InsertNode_TreeNode, right) == 0x08 && offsetof(InsertNode_TreeNode, value) == 0x0c &&
               offsetof(InsertNode_TreeNode, color) == 0x10, "TreeNode");

struct TreeObj {
    uint32_t field0;  /* 0x00 */
    InsertNode_TreeNode *head;   /* 0x04 */
    uint32_t field8;  /* 0x08 */
    uint32_t count;   /* 0x0c */
};
_Static_assert(offsetof(TreeObj, head) == 0x04 && offsetof(TreeObj, count) == 0x0c, "TreeObj");

static InsertNode_TreeNode *Tree_Nil(void) {
    return (InsertNode_TreeNode *)(uint32_t)Surface_RegistryNil;
}

/* inserts a node into a red-black tree using an insertion hint and rebalances */
GAME_FN(0x4acc60, THISCALL, InsertNode_TreeNode **, SurfaceSet_InsertNode,
        (TreeObj *tree, InsertNode_TreeNode **out, InsertNode_TreeNode *pos, InsertNode_TreeNode *hint, uint32_t *value)) {
    uint32_t lock_outer = 0;
    uint32_t lock_a = (uint32_t)hint;
    uint32_t lock_b = (uint32_t)value;
    uint32_t lock_c = (uint32_t)pos;
    uint32_t lock_d = 0;

    CALL(CritSec_Enter, &lock_outer);

    InsertNode_TreeNode *new_node = (InsertNode_TreeNode *)CALL(Mem_Alloc, 0x14);
    new_node->parent = hint;
    new_node->color = 0;
    new_node->left = Tree_Nil();
    new_node->right = Tree_Nil();
    CALL(Vector_ConstructDword, &new_node->value, value);

    uint32_t old_count = tree->count;
    InsertNode_TreeNode *head = tree->head;
    tree->count = old_count + 1;

    if (hint == head || pos != Tree_Nil() || *value < hint->value) {
        hint->left = new_node;
        if (hint == head) {
            head->parent = new_node;
            head->right = new_node;
        } else if (hint == head->left) {
            head->left = new_node;
        }
    } else {
        hint->right = new_node;
        if (hint == head->right) {
            head->right = new_node;
        }
    }

    InsertNode_TreeNode *cur = new_node;
    while (cur != head->parent) {
        InsertNode_TreeNode *parent = cur->parent;
        if (parent->color != 0) break;

        InsertNode_TreeNode *grand = parent->parent;
        if (parent == grand->left) {
            InsertNode_TreeNode *uncle = grand->right;
            if (uncle->color != 0) {
                if (cur == parent->right) {
                    /* left rotation around the parent */
                    CALL(CritSec_Enter, &lock_a);
                    cur = parent;
                    InsertNode_TreeNode *pivot = cur->right;
                    InsertNode_TreeNode *middle = pivot->left;
                    cur->right = middle;
                    if (middle != Tree_Nil()) middle->parent = cur;
                    pivot->parent = cur->parent;
                    if (cur == head->parent) {
                        head->parent = pivot;
                    } else {
                        InsertNode_TreeNode *upper = cur->parent;
                        if (cur == upper->left) upper->left = pivot;
                        else upper->right = pivot;
                    }
                    pivot->left = cur;
                    cur->parent = pivot;
                    CALL_THIS(AT_CritSec_Leave, &lock_a);
                }

                parent = cur->parent;
                parent->color = 1;
                grand = parent->parent;
                grand->color = 0;

                /* right rotation around the grandparent */
                CALL(CritSec_Enter, &lock_b);
                InsertNode_TreeNode *g = grand;
                InsertNode_TreeNode *pivot = g->left;
                InsertNode_TreeNode *middle = pivot->right;
                g->left = middle;
                if (middle != Tree_Nil()) middle->parent = g;
                pivot->parent = g->parent;
                if (g == head->parent) {
                    head->parent = pivot;
                } else {
                    InsertNode_TreeNode *gp = g->parent;
                    if (g == gp->right) gp->right = pivot;
                    else gp->left = pivot;
                }
                pivot->right = g;
                g->parent = pivot;
                CALL_THIS(AT_CritSec_Leave, &lock_b);
            } else {
                parent->color = 1;
                uncle->color = 1;
                grand->color = 0;
                cur = grand;
            }
        } else {
            InsertNode_TreeNode *uncle = grand->left;
            if (uncle->color != 0) {
                if (cur == parent->left) {
                    /* right rotation around the parent */
                    CALL(CritSec_Enter, &lock_c);
                    cur = parent;
                    InsertNode_TreeNode *pivot = cur->left;
                    InsertNode_TreeNode *middle = pivot->right;
                    cur->left = middle;
                    if (middle != Tree_Nil()) middle->parent = cur;
                    pivot->parent = cur->parent;
                    if (cur == head->parent) {
                        head->parent = pivot;
                    } else {
                        InsertNode_TreeNode *upper = cur->parent;
                        if (cur == upper->right) upper->right = pivot;
                        else upper->left = pivot;
                    }
                    pivot->right = cur;
                    cur->parent = pivot;
                    CALL_THIS(AT_CritSec_Leave, &lock_c);
                }

                parent = cur->parent;
                parent->color = 1;
                grand = parent->parent;
                grand->color = 0;

                /* left rotation around the grandparent */
                CALL(CritSec_Enter, &lock_d);
                InsertNode_TreeNode *g = grand;
                InsertNode_TreeNode *pivot = g->right;
                InsertNode_TreeNode *middle = pivot->left;
                g->right = middle;
                if (middle != Tree_Nil()) middle->parent = g;
                pivot->parent = g->parent;
                if (g == head->parent) {
                    head->parent = pivot;
                } else {
                    InsertNode_TreeNode *gp = g->parent;
                    if (g == gp->left) gp->left = pivot;
                    else gp->right = pivot;
                }
                pivot->left = g;
                g->parent = pivot;
                CALL_THIS(AT_CritSec_Leave, &lock_d);
            } else {
                parent->color = 1;
                uncle->color = 1;
                grand->color = 0;
                cur = grand;
            }
        }
    }

    head->parent->color = 1;
    *out = new_node;
    CALL_THIS(AT_CritSec_Leave, &lock_outer);
    return out;
}

/* forwards the incoming this pointer to a thiscall helper, stores its result through out and returns out */
GAME_FN(0x4acf60, THISCALL, uint32_t *, SurfaceSet_StoreLowerBound, (void *self, uint32_t *out, uint32_t key)) {
    *out = CALL(SurfaceSet_LowerBound, self, key);
    return out;
}

/* std::map-style iterator decrement: *self is a tree node pointer, moved to the previous node */
GAME_FN(0x4acf80, THISCALL, uint32_t, SurfaceSet_IterPrev, (uint32_t *self)) {
    uint32_t lock[2];
    uint32_t *node;
    CALL(CritSec_Enter, &lock[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else if (node[0] != Surface_RegistryNil) {
        uint32_t *down = (uint32_t *)node[0];
        uint32_t next;
        CALL(CritSec_Enter, &lock[0]);
        next = down[2];
        while (next != Surface_RegistryNil) {
            down = (uint32_t *)next;
            next = down[2];
        }
        CALL_THIS(AT_CritSec_Leave, &lock[0]);
        *self = (uint32_t)down;
    } else {
        uint32_t *parent = (uint32_t *)node[1];
        if (*self == parent[0]) {
            do {
                *self = (uint32_t)parent;
                parent = (uint32_t *)parent[1];
            } while (*self == parent[0]);
        }
        *self = (uint32_t)parent;
    }
    return CALL_THIS(AT_CritSec_Leave, &lock[0]);
}

/* std::map-style lower_bound under a lock guard: returns first node whose key (+0xc) >= *key, else the head */
GAME_FN(0x4ad040, THISCALL, uint32_t *, SurfaceSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t lock;
    uint32_t *match, *node, *nil;
    CALL(CritSec_Enter, &lock);
    match = (uint32_t *)self[1];
    node = (uint32_t *)match[1];
    nil = (uint32_t *)Surface_RegistryNil;
    if (node != nil) {
        uint32_t wanted = *key;
        do {
            if (node[3] < wanted) {
                node = (uint32_t *)node[2];
            } else {
                match = node;
                node = (uint32_t *)node[0];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}

/* std::map-style upper_bound on a uint key, taken under a lock object; returns the first node with key > *pkey, else the head */
GAME_FN(0x4ad090, THISCALL, uint32_t *, SurfaceSet_UpperBound, (uint32_t *self, uint32_t *pkey)) {
    uint32_t lock;
    uint32_t *match, *node, *nil;
    CALL(CritSec_Enter, &lock);
    match = (uint32_t *)self[1];
    node = (uint32_t *)match[1];
    nil = (uint32_t *)Surface_RegistryNil;
    if (node != nil) {
        uint32_t key = *pkey;
        do {
            if (key < node[3]) {
                match = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);
    return match;
}

/* calls one helper with the incoming this pointer, then tail-calls another */
GAME_FN(0x545950, THISCALL, uint32_t, SpareTree_StaticInit, (uint32_t self)) {
    CALL(SpareTree_ConstructGlobal, self);
    return CALL_THIS(AT_SpareTree_AtExit, self);
}

/* stores the incoming this (ECX) into a 4-byte scratch slot, then constructs the global
   SpareTree with pointers into that slot */
GAME_FN(0x545960, THISCALL, uint32_t, SpareTree_ConstructGlobal, (uint32_t self)) {
    uint8_t slot[4];
    *(uint32_t *)slot = self;
    return CALL(SpareTree_Construct, &SpareTree_Global, &slot[3], &slot[2]);
}

/* registers the function at SpareTree_StaticDestruct with the CRT exit-time handler list */
GAME_FN(0x545980, CDECLCALL, uint32_t, SpareTree_AtExit, (void)) {
    return CALL(Exit_Register, AT_SpareTree_StaticDestruct);
}

/* guarded one-time teardown of a global refcounted container and its lock */
GAME_FN(0x545990, CDECLCALL, void, SpareTree_StaticDestruct, (void)) {
    uint8_t flags = SpareTree_Initialized;
    if (flags & 1) return;
    SpareTree_Initialized = flags | 1;

    uint32_t slot = ADDR(SpareTree_Global);
    uint32_t items = SpareTree_Nodes;
    uint32_t first = *(uint32_t *)(uintptr_t)items;
    CALL(SpareTree_EraseRange, (uint32_t *)ADDR(SpareTree_Global), &slot, first, items);

    CALL(Mem_Free, SpareTree_Nodes);
    SpareTree_Nodes = 0;
    SpareTree_NodeCount = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&slot);

    SpareTree_NilUsers--;
    if (SpareTree_NilUsers == 0) {
        CALL(Mem_Free, SpareTree_Nil);
        SpareTree_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)(uintptr_t)&slot);
}

/* constructor: sets two bytes, then creates the sentinel head node of an embedded tree/list, allocating the shared head on first use */
GAME_FN(0x545a20, THISCALL, uint8_t *, SpareTree_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock;
    uint32_t zero = 0;
    uint32_t *node;
    uint32_t *head;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, &lock);
    if (GAME_VAR(uint32_t *, ADDR(SpareTree_Nil)) == NULL) {
        node = (uint32_t *)CALL(Mem_Alloc, 0x14);
        node[1] = zero;
        node[4] = 1;
        GAME_VAR(uint32_t *, ADDR(SpareTree_Nil)) = node;
        node[0] = zero;
        GAME_VAR(uint32_t *, ADDR(SpareTree_Nil))[2] = zero;
    }
    GAME_VAR(uint32_t, ADDR(SpareTree_NilUsers)) = GAME_VAR(uint32_t, ADDR(SpareTree_NilUsers)) + 1;
    head = GAME_VAR(uint32_t *, ADDR(SpareTree_Nil));
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)head;
    node[4] = zero;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = zero;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, &lock);
    return self;
}

/* tree erase(first, last): clears the whole tree when the range is begin()..end(), else erases each element */
GAME_FN(0x545af0, THISCALL, uint32_t *, SpareTree_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t guard[2];
    uint32_t erased[1];
    uint32_t *head = (uint32_t *)self[1];
    if (self[3] != 0 && first == head[0] && last == (uint32_t)head) {
        uint32_t *node;
        uint32_t *next;
        CALL(CritSec_Enter, guard);
        node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        while ((uint32_t)node != SpareTree_Nil) {
            CALL(EraseAll_0x546140, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = SpareTree_Nil;
        self[3] = 0;
        head = (uint32_t *)self[1];
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, guard);
        return out;
    }
    while (first != last) {
        uint32_t position = first;
        CALL(Next_0x5461d0, &first);
        CALL(Erase_0x545c20, self, erased, position);
    }
    *out = first;
    return out;
}

/* calls two initialization helpers in sequence */
GAME_FN(0x54a3d0, CDECLCALL, uint32_t, PoolTree_StaticInit, (void)) {
    CALL(PoolTree_ConstructGlobal);
    return CALL(PoolTree_AtExit);
}

/* invokes the method on global object PoolTree_Object with two adjacent stack-byte output parameters */
GAME_FN(0x54a3e0, CDECLCALL, uint32_t, PoolTree_ConstructGlobal, (void)) {
    uint32_t slot = ORIG_STACK(uint32_t, 0x0);
    return CALL(PoolTree_Construct, (uint8_t *)ADDR(PoolTree_Object), (uint8_t *)&slot + 3, (uint8_t *)&slot + 2);
}

/* registers a callback/label (address PoolTree_StaticDestruct) with the handler at Exit_Register */
GAME_FN(0x54a400, CDECLCALL, uint32_t, PoolTree_AtExit, (void)) {
    return CALL(Exit_Register, AT_PoolTree_StaticDestruct);
}

/* one-shot teardown of the global tree and its associated resources */
GAME_FN(0x54a410, CDECLCALL, void, PoolTree_StaticDestruct, (void)) {
    uint8_t flags = PoolTree_StaticGuard;
    if (flags & 1) {
        return;
    }
    PoolTree_StaticGuard = flags | 1;

    uint32_t node = ADDR(PoolTree_Object);
    uint32_t *range = (uint32_t *)GAME_VAR(uint32_t, 0xa52e74);
    CALL(PoolTree_EraseRange, ADDR(PoolTree_Object), &node, *range, (uint32_t)range);

    CALL(Mem_Free, GAME_VAR(uint32_t, 0xa52e74));
    GAME_VAR(uint32_t, 0xa52e74) = 0;
    GAME_VAR(uint32_t, 0xa52e7c) = 0;
    CALL(CritSec_Enter, (uint32_t)&node);

    if (--PoolTree_NilUsers == 0) {
        CALL(Mem_Free, PoolTree_Nil);
        PoolTree_Nil = 0;
    }
    CALL(CritSec_Leave);
}

/* one node of the tree, as the original lays it out */
typedef struct PoolTreeNode {
    uint32_t left;       /* 0x00 */
    uint32_t parent;     /* 0x04 */
    uint32_t right;      /* 0x08 */
    uint32_t unused;     /* 0x0c, never touched here */
    uint32_t is_nil;     /* 0x10 */
} PoolTreeNode;

/* the container itself: two bytes copied in, the head node and a count */
typedef struct PoolTree {
    uint8_t a;              /* 0x00 */
    uint8_t b;              /* 0x01 */
    PoolTreeNode *head;     /* 0x04 */
    uint8_t spare;          /* 0x08 */
    uint32_t count;         /* 0x0c */
} PoolTree;

/* constructs a small container (std::map/set-like) with a lazily allocated shared sentinel node */
GAME_FN(0x54a4a0, THISCALL, uint8_t *, PoolTree_Construct, (PoolTree *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock = 0;
    PoolTreeNode *nil;
    PoolTreeNode *head;
    PoolTreeNode *node;

    self->a = *b;
    self->b = *a;
    self->spare = 0;
    CALL(CritSec_Enter, &lock);
    if (PoolTree_Nil == 0) {
        nil = (PoolTreeNode *)CALL(Mem_Alloc, 0x14);
        nil->parent = 0;
        nil->is_nil = 1;
        PoolTree_Nil = (uint32_t)nil;
        nil->left = 0;
        GAME_VAR(uint32_t *, ADDR(PoolTree_Nil))[2] = 0;
    }
    PoolTree_NilUsers++;
    head = (PoolTreeNode *)PoolTree_Nil;
    node = (PoolTreeNode *)CALL(Mem_Alloc, 0x14);
    node->parent = (uint32_t)head;
    node->is_nil = 0;
    self->head = node;
    self->count = 0;
    node->left = (uint32_t)node;
    node = self->head;
    node->right = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return (uint8_t *)self;
}

/* tree container erase(first, last): clears everything when the range covers the whole container, else erases one node at a time */
GAME_FN(0x54a570, THISCALL, uint32_t *, PoolTree_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t outer_guard[4];
    uint32_t inner_guard[4];
    uint32_t erased[4];
    uint32_t cur = first;
    uint32_t *head = (uint32_t *)self[1];

    if (self[3] != 0 && cur == head[0] && last == (uint32_t)head) {
        uint32_t node;
        uint32_t next;
        CALL(CritSec_Enter, outer_guard);
        node = ((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, inner_guard);
        next = node;
        if (node != PoolTree_Nil) {
            do {
                CALL(EraseAll_0x54abc0, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL(Mem_Free, node);
                node = next;
            } while (next != PoolTree_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, inner_guard);
        ((uint32_t *)self[1])[1] = PoolTree_Nil;
        self[3] = 0;
        head = (uint32_t *)self[1];
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        *out = ((uint32_t *)self[1])[0];
        CALL_THIS(AT_CritSec_Leave, outer_guard);
        return out;
    }

    while (cur != last) {
        uint32_t old = cur;
        CALL(TreeIterator_Next, &cur);
        CALL(Erase_0x54a6a0, self, erased, old);
    }
    *out = cur;
    return out;
}

typedef struct TreeIterator TreeIterator;

struct TreeIterator {
    TreeNode *node; /* 0x00 */
};
_Static_assert(offsetof(TreeIterator, node) == 0, "TreeIterator");

/* advances an RB-tree iterator to its in-order successor */
GAME_FN(0x54ac50, THISCALL, uint32_t, TreeIterator_Next, (TreeIterator *self)) {
    uint32_t outer_token, inner_token;

    CALL(CritSec_Enter, &outer_token);

    TreeNode *cur = self->node;
    TreeNode *sentinel = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil));
    TreeNode *right = cur->right;

    if (right != sentinel) {
        CALL(CritSec_Enter, &inner_token);
        TreeNode *successor = right;
        TreeNode *next = successor->left;
        sentinel = GAME_VAR(TreeNode *, ADDR(PoolTree_Nil)); /* read again, the lock call may have changed it */
        while (next != sentinel) {
            successor = next;
            next = successor->left;
        }
        CALL_THIS(AT_CritSec_Leave, &inner_token);
        self->node = successor;
        cur = successor;
    } else {
        TreeNode *up = cur->parent;
        while (cur == up->right) {
            self->node = up;
            cur = up;
            up = up->parent;
        }
        if (cur->right != up) {
            self->node = up;
            cur = up;
        }
    }

    return CALL_THIS(AT_CritSec_Leave, &outer_token);
}

GAME_EMPTY_INIT(0x54ad00, Tree_StaticInit1)
GAME_EMPTY_INIT(0x54ad30, Tree_StaticInit2)
GAME_EMPTY_INIT(0x54ad60, Tree_StaticInit3)
GAME_EMPTY_INIT(0x54ad90, Tree_StaticInit4)

/* one node of the sound set's ring: next/prev close the circle, head points at the shared nil node */
typedef struct SoundSetNode {
    struct SoundSetNode *next;   /* 0x00 */
    struct SoundSetNode *head;   /* 0x04 */
    struct SoundSetNode *prev;   /* 0x08 */
    uint32_t field_0c;           /* 0x0c */
    uint32_t users;              /* 0x10 */
} SoundSetNode;
_Static_assert(sizeof(SoundSetNode) == 0x14, "SoundSetNode");

typedef struct SoundSet {
    uint8_t flag_b;          /* 0x00 */
    uint8_t flag_a;          /* 0x01 */
    uint8_t pad_02[2];
    SoundSetNode *node;      /* 0x04 */
    uint8_t flag_08;         /* 0x08 */
    uint8_t pad_09[3];
    uint32_t field_0c;       /* 0x0c */
} SoundSet;
_Static_assert(sizeof(SoundSet) == 0x10, "SoundSet");

/* constructor: copies two flag bytes and builds the list header, creating the shared nil node on first use */
GAME_FN(0x55ef40, THISCALL, uint8_t *, SoundSet_Construct, (uint8_t *self_, uint8_t *a, uint8_t *b)) {
    SoundSet *self = (SoundSet *)self_;
    uint32_t critsec = 0;

    self->flag_b = *b;
    self->flag_a = *a;
    self->flag_08 = 0;
    CALL(CritSec_Enter, &critsec);
    if (Sound_SetNil == 0) {
        SoundSetNode *nil = (SoundSetNode *)CALL(Mem_Alloc, 0x14);
        nil->head = NULL;
        nil->users = 1;
        Sound_SetNil = (uint32_t)(uintptr_t)nil;
        nil->next = NULL;
        GAME_VAR(uint32_t *, ADDR(Sound_SetNil))[2] = 0;
    }
    Sound_SetNilUsers++;
    SoundSetNode *head = (SoundSetNode *)(uintptr_t)Sound_SetNil;
    SoundSetNode *node = (SoundSetNode *)CALL(Mem_Alloc, 0x14);
    node->head = head;
    node->users = 0;
    self->node = node;
    self->field_0c = 0;
    node->next = node;
    node = self->node;
    node->prev = node;
    CALL_THIS(AT_CritSec_Leave, &critsec);
    return self_;
}

/* runs the node insert helper and reports a fresh entry in the out pair */
static uint32_t *Insert_New(uint32_t *self, uint32_t **keyslot, uint32_t *cur, uint32_t *parent, uint32_t *key, uint32_t *out) {
    uint32_t *node = (uint32_t *)CALL(SoundSet_InsertNode, self, keyslot, cur, parent, key);
    out[0] = *node;
    out[1] = 1;
    return out;
}

/* std::set-style insert: finds the position under the lock, then either inserts the key or reports the equal entry already there */
GAME_FN(0x55f010, THISCALL, uint32_t, SoundSet_Insert, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *header = (uint32_t *)self[1];
    uint32_t *cur = (uint32_t *)header[1];
    uint32_t *parent = header;
    int go_left = 1;

    CALL(CritSec_Enter, &lock);
    uint32_t *nil = (uint32_t *)Sound_SetNil;
    while (cur != nil) {
        parent = cur;
        go_left = *key < cur[3];
        cur = go_left ? (uint32_t *)cur[0] : (uint32_t *)cur[2];
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (FIELD(uint8_t, self, 8) != 0)
        return (uint32_t)Insert_New(self, &key, cur, parent, key, out);

    uint32_t *iter = parent;
    if (go_left) {
        if (parent == *(uint32_t **)self[1])
            return (uint32_t)Insert_New(self, &key, cur, parent, key, out);
        CALL(SoundSetIterator_Next, &iter);
    }
    if (iter[3] < *key)
        return (uint32_t)Insert_New(self, &key, cur, parent, key, out);
    out[0] = (uint32_t)iter;
    out[1] = 0;
    return (uint32_t)out;
}

/* tree container erase(first, last): clears the whole tree when the range is everything, otherwise erases one by one */
GAME_FN(0x55f140, THISCALL, uint32_t *, SoundSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    /* self[1] is the tree's header node and self[3] its size: begin() is the leftmost node, end() the header */
    if (self[3] != 0 && first == (uint32_t *)*(uint32_t *)self[1] && last == (uint32_t *)self[1]) {
        uint32_t lock[2];
        CALL(CritSec_Enter, lock);
        uint32_t *node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL(CritSec_Enter, &last);
        while (Sound_SetNil != (uint32_t)node) {
            uint32_t *next;
            CALL(SoundSet_EraseSubtree, self, node[2]);
            next = (uint32_t *)node[0];
            CALL(Mem_Free, node);
            node = next;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        ((uint32_t *)self[1])[1] = Sound_SetNil;
        self[3] = 0;
        *(uint32_t *)self[1] = self[1];
        ((uint32_t *)self[1])[2] = self[1];
        *out = *(uint32_t *)self[1];
        CALL_THIS(AT_CritSec_Leave, lock);
        return out;
    }
    while (first != last) {
        uint32_t *old = first;
        uint32_t unused;
        CALL(SoundSetIterator_Increment, &first);
        CALL(SoundSet_EraseNode, self, &unused, old);
    }
    *out = (uint32_t)first;
    return out;
}

#define NIL_A3708 Sound_SetNil
#define W(a, i) (((uint32_t *)(a))[i])

static void RbRotL(uint32_t head, uint32_t x) {
    uint32_t lk, y;
    CALL(CritSec_Enter, &lk);
    y = W(x, 2);
    W(x, 2) = W(y, 0);
    if (W(y, 0) != NIL_A3708) W(W(y, 0), 1) = x;
    W(y, 1) = W(x, 1);
    if (x == W(head, 1)) {
        W(head, 1) = y;
    } else {
        uint32_t p = W(x, 1);
        if (x == W(p, 0)) W(p, 0) = y; else W(p, 2) = y;
    }
    W(y, 0) = x;
    W(x, 1) = y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

static void RbRotR(uint32_t head, uint32_t x) {
    uint32_t lk, y;
    CALL(CritSec_Enter, &lk);
    y = W(x, 0);
    W(x, 0) = W(y, 2);
    if (W(y, 2) != NIL_A3708) W(W(y, 2), 1) = x;
    W(y, 1) = W(x, 1);
    if (x == W(head, 1)) {
        W(head, 1) = y;
    } else {
        uint32_t p = W(x, 1);
        if (x == W(p, 2)) W(p, 2) = y; else W(p, 0) = y;
    }
    W(y, 2) = x;
    W(x, 1) = y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* std::map (red-black tree) erase(iterator): returns the iterator following the erased node via ret */
GAME_FN(0x55f270, THISCALL, uint32_t *, SoundSet_EraseNode, (uint32_t this_, uint32_t *ret, uint32_t node)) {
    uint32_t lk0, lk1;
    uint32_t x = node, edi, esi, eax, head, s;

    CALL(SoundSetIterator_Increment, &node);
    CALL(CritSec_Enter, &lk0);
    edi = W(x, 0);
    if (edi == NIL_A3708) {
        edi = W(x, 2);
        goto repl;
    }
    esi = W(x, 2);
    if (esi == NIL_A3708) goto repl;

    CALL(CritSec_Enter, &lk1);
    eax = W(esi, 0);
    while (eax != NIL_A3708) {
        esi = eax;
        eax = W(esi, 0);
    }
    CALL_THIS(AT_CritSec_Leave, &lk1);
    edi = W(esi, 2);
    if (esi == x) goto repl;

    W(W(x, 0), 1) = esi;
    W(esi, 0) = W(x, 0);
    if (esi == W(x, 2)) {
        W(edi, 1) = esi;
    } else {
        W(edi, 1) = W(esi, 1);
        W(W(esi, 1), 0) = edi;
        W(esi, 2) = W(x, 2);
        W(W(x, 2), 1) = esi;
    }
    head = W(this_, 1);
    if (W(head, 1) == x) {
        W(head, 1) = esi;
    } else {
        eax = W(x, 1);
        if (W(eax, 0) == x) W(eax, 0) = esi; else W(eax, 2) = esi;
    }
    W(esi, 1) = W(x, 1);
    {
        uint32_t t = W(esi, 4);
        W(esi, 4) = W(x, 4);
        W(x, 4) = t;
    }
    goto fix;

repl:
    W(edi, 1) = W(x, 1);
    head = W(this_, 1);
    if (W(head, 1) == x) {
        W(head, 1) = edi;
    } else {
        eax = W(x, 1);
        if (W(eax, 0) == x) W(eax, 0) = edi; else W(eax, 2) = edi;
    }
    head = W(this_, 1);
    if (W(head, 0) == x) {
        if (W(x, 2) == NIL_A3708) {
            W(head, 0) = W(x, 1);
        } else {
            esi = edi;
            CALL(CritSec_Enter, &lk1);
            eax = W(edi, 0);
            while (eax != NIL_A3708) {
                esi = eax;
                eax = W(esi, 0);
            }
            CALL_THIS(AT_CritSec_Leave, &lk1);
            W(W(this_, 1), 0) = esi;
        }
    }
    head = W(this_, 1);
    if (W(head, 2) == x) {
        if (W(x, 0) == NIL_A3708) {
            W(head, 2) = W(x, 1);
        } else {
            esi = edi;
            CALL(CritSec_Enter, &lk1);
            eax = W(edi, 2);
            while (eax != NIL_A3708) {
                esi = eax;
                eax = W(esi, 2);
            }
            CALL_THIS(AT_CritSec_Leave, &lk1);
            W(W(this_, 1), 2) = esi;
        }
    }

fix:
    if (W(x, 4) == 1) {
        for (;;) {
            uint32_t p;
            head = W(this_, 1);
            if (edi == W(head, 1)) break;
            if (W(edi, 4) != 1) break;
            p = W(edi, 1);
            if (edi == W(p, 0)) {
                s = W(p, 2);
                if (W(s, 4) == 0) {
                    W(s, 4) = 1;
                    W(W(edi, 1), 4) = 0;
                    RbRotL(head, W(edi, 1));
                    s = W(W(edi, 1), 2);
                }
                if (W(W(s, 0), 4) == 1 && W(W(s, 2), 4) == 1) {
                    W(s, 4) = 0;
                    edi = W(edi, 1);
                    continue;
                }
                if (W(W(s, 2), 4) == 1) {
                    W(W(s, 0), 4) = 1;
                    W(s, 4) = 0;
                    RbRotR(head, s);
                    s = W(W(edi, 1), 2);
                }
                W(s, 4) = W(W(edi, 1), 4);
                W(W(edi, 1), 4) = 1;
                W(W(s, 2), 4) = 1;
                RbRotL(head, W(edi, 1));
                break;
            } else {
                s = W(p, 0);
                if (W(s, 4) == 0) {
                    W(s, 4) = 1;
                    W(W(edi, 1), 4) = 0;
                    RbRotR(head, W(edi, 1));
                    s = W(W(edi, 1), 0);
                }
                if (W(W(s, 2), 4) == 1 && W(W(s, 0), 4) == 1) {
                    W(s, 4) = 0;
                    edi = W(edi, 1);
                    continue;
                }
                if (W(W(s, 0), 4) == 1) {
                    W(W(s, 2), 4) = 1;
                    W(s, 4) = 0;
                    RbRotL(head, s);
                    s = W(W(edi, 1), 0);
                }
                W(s, 4) = W(W(edi, 1), 4);
                W(W(edi, 1), 4) = 1;
                W(W(s, 0), 4) = 1;
                RbRotR(head, W(edi, 1));
                break;
            }
        }
        W(edi, 4) = 1;
    }
    CALL(Mem_Free, x);
    W(this_, 3) = W(this_, 3) - 1;
    *ret = node;
    CALL_THIS(AT_CritSec_Leave, &lk0);
    return ret;
}

/* a node of the red-black tree behind the sound set, as MSVC6 lays it out */
typedef struct EraseSubtree_TreeNode {
    struct EraseSubtree_TreeNode *left;      /* 0x00 */
    struct EraseSubtree_TreeNode *parent;    /* 0x04  the header's parent is the root */
    struct EraseSubtree_TreeNode *right;     /* 0x08 */
    uint32_t key;               /* 0x0c */
    uint32_t black;             /* 0x10  0 = red, 1 = black */
} EraseSubtree_TreeNode;

/* the shared nil sentinel, read from the original's global */
static EraseSubtree_TreeNode *SetNil(void) { return GAME_VAR(EraseSubtree_TreeNode *, ADDR(Sound_SetNil)); }

/* the set object; only the header pointer and the node count are used here */
typedef struct EraseSubtree_SoundSet {
    uint32_t unknown0;          /* 0x00 */
    EraseSubtree_TreeNode *header;           /* 0x04 */
    uint32_t unknown1;          /* 0x08 */
    uint32_t count;             /* 0x0c */
} EraseSubtree_SoundSet;

/* recursively frees all nodes of a tree (RB-tree style, sentinel at Sound_SetNil) */
GAME_FN(0x55f790, THISCALL, uint32_t, SoundSet_EraseSubtree, (EraseSubtree_SoundSet *self, EraseSubtree_TreeNode *node)) {
    uint32_t lock = 0;
    CALL(CritSec_Enter, &lock);
    if (node != SetNil()) {
        do {
            CALL(SoundSet_EraseSubtree, self, node->right);
            EraseSubtree_TreeNode *next = node->left;
            CALL(Mem_Free, node);
            node = next;
        } while (node != SetNil());
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}

typedef struct InsertNode_SoundSet {
    uint32_t unknown_00;        /* 0x00 */
    EraseSubtree_TreeNode *header;           /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t count;             /* 0x0c */
} InsertNode_SoundSet;

#define NIL_NODE ((EraseSubtree_TreeNode *)Sound_SetNil)

static void InsertNode_RotateLeft(InsertNode_SoundSet *self, EraseSubtree_TreeNode *x)
{
    uint32_t lock[2];
    CALL(CritSec_Enter, lock);
    EraseSubtree_TreeNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL_NODE) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    EraseSubtree_TreeNode *header = self->header;
    if (x == header->parent) {
        header->parent = y;
    } else {
        EraseSubtree_TreeNode *up = x->parent;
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

static void InsertNode_RotateRight(InsertNode_SoundSet *self, EraseSubtree_TreeNode *x)
{
    uint32_t lock[2];
    CALL(CritSec_Enter, lock);
    EraseSubtree_TreeNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL_NODE) {
        y->right->parent = x;
    }
    y->parent = x->parent;
    EraseSubtree_TreeNode *header = self->header;
    if (x == header->parent) {
        header->parent = y;
    } else {
        EraseSubtree_TreeNode *up = x->parent;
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
GAME_FN(0x55f820, THISCALL, EraseSubtree_TreeNode **, SoundSet_InsertNode,
        (InsertNode_SoundSet *self, EraseSubtree_TreeNode **out, uint32_t where, EraseSubtree_TreeNode *parent, uint32_t *key))
{
    uint32_t lock[2];
    EraseSubtree_TreeNode *node;
    uint32_t *header;
    CALL(CritSec_Enter, lock);
    node = (EraseSubtree_TreeNode *)CALL(Mem_Alloc, sizeof(EraseSubtree_TreeNode));
    node->parent = parent;
    node->black = 0;
    *(uint32_t *)&node->left = Sound_SetNil;
    *(uint32_t *)&node->right = Sound_SetNil;
    CALL(Vector_ConstructDword, &node->key, key);
    self->count++;
    if (parent == (EraseSubtree_TreeNode *)((uint32_t *)self)[1] || where != Sound_SetNil || *key < parent->key) {
        parent->left = node;
        header = (uint32_t *)((uint32_t *)self)[1];
        if (parent == (EraseSubtree_TreeNode *)header) {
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
    EraseSubtree_TreeNode *x = node;
    if (x != (self)->header->parent) {
        do {
            EraseSubtree_TreeNode *up = x->parent;
            if (up->black != 0) {
                break;
            }
            EraseSubtree_TreeNode *grand = up->parent;
            if (up == grand->left) {
                EraseSubtree_TreeNode *uncle = grand->right;
                if (uncle->black == 0) {
                    up->black = 1;
                    uncle->black = 1;
                    x->parent->parent->black = 0;
                    x = x->parent->parent;
                } else {
                    if (x == up->right) {
                        x = up;
                        InsertNode_RotateLeft(self, x);
                    }
                    x->parent->black = 1;
                    x->parent->parent->black = 0;
                    InsertNode_RotateRight(self, x->parent->parent);
                }
            } else {
                EraseSubtree_TreeNode *uncle = grand->left;
                if (uncle->black == 0) {
                    up->black = 1;
                    uncle->black = 1;
                    x->parent->parent->black = 0;
                    x = x->parent->parent;
                } else {
                    if (x == up->left) {
                        x = up;
                        InsertNode_RotateRight(self, x);
                    }
                    x->parent->black = 1;
                    x->parent->parent->black = 0;
                    InsertNode_RotateLeft(self, x->parent->parent);
                }
            }
        } while (x != (self)->header->parent);
    }
    (self)->header->parent->black = 1;
    *out = node;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}

/* node of the map's red-black tree: left, parent, right at 0/4/8 */
/* std::map/set iterator operator++ (in-order successor) */
GAME_FN(0x55fb20, THISCALL, uint32_t, SoundSetIterator_Increment, (TreeNode **it)) {
    uint32_t guard, inner_guard;
    CALL(CritSec_Enter, &guard);
    TreeNode *node = *it;
    TreeNode *nil = (TreeNode *)Sound_SetNil;
    TreeNode *right = node->right;
    if (right == nil) {
        TreeNode *parent = node->parent;
        if (*it == parent->right) {
            do {
                *it = parent;
                parent = parent->parent;
            } while (*it == parent->right);
        }
        if ((*it)->right != parent) {
            *it = parent;
        }
    } else {
        CALL(CritSec_Enter, &inner_guard);
        nil = (TreeNode *)Sound_SetNil;
        TreeNode *walk = right;
        TreeNode *child = walk->left;
        while (child != nil) {
            walk = child;
            child = walk->left;
        }
        CALL_THIS(AT_CritSec_Leave, &inner_guard);
        *it = walk;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}

/* looks up an object by id and stores the found node through out */
GAME_FN(0x55fbd0, THISCALL, uint32_t *, SoundSet_StoreLowerBound, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(SoundSet_LowerBound, self, id);
    return out;
}

/* looks up an object by id and stores the found node through out */
GAME_FN(0x55fbf0, THISCALL, uint32_t *, SoundSet_StoreUpperBound, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(SoundSet_UpperBound, self, id);
    return out;
}

/* std::map-style red-black tree iterator: advance to the next node (operator++ on iterator at *self) */
GAME_FN(0x55fc10, THISCALL, uint32_t, SoundSetIterator_Next, (uint32_t *self)) {
    uint32_t guard[2];
    uint32_t *node;
    CALL(CritSec_Enter, &guard[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)((uint32_t *)node[1])[1]) == node) {
        *self = node[2];
    } else {
        uint32_t left = node[0];
        if (left == Sound_SetNil) {
            uint32_t *parent = (uint32_t *)node[1];
            if (*self == parent[0]) {
                do {
                    *self = (uint32_t)parent;
                    parent = (uint32_t *)parent[1];
                } while (*self == parent[0]);
            }
            *self = (uint32_t)parent;
        } else {
            uint32_t right;
            CALL(CritSec_Enter, &guard[0]);
            right = ((uint32_t *)left)[2];
            while (right != Sound_SetNil) {
                left = right;
                right = ((uint32_t *)left)[2];
            }
            CALL_THIS(AT_CritSec_Leave, &guard[0]);
            *self = left;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &guard[0]);
}

/* std::map lower_bound: the first node whose key is not less than *key, else the head node */
GAME_FN(0x55fcd0, THISCALL, uint32_t *, SoundSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    uint32_t *found = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)found[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    while (node != nil) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            found = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return found;
}

/* std::map upper_bound: the first node whose key is greater than *key, else the head node */
GAME_FN(0x55fd20, THISCALL, uint32_t *, SoundSet_UpperBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    uint32_t *found = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)found[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    if (node != nil) {
        uint32_t target = *key;
        do {
            if (target < node[3]) {
                found = node;
                node = (uint32_t *)node[0];
            } else {
                node = (uint32_t *)node[2];
            }
        } while (node != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return found;
}

/* steps from first to last, adding one to *count per step */
GAME_FN(0x55fd70, CDECLCALL, void, SoundSet_Distance, (uint32_t first, uint32_t last, int32_t *count)) {
    if (first == last) {
        return;
    }
    do {
        ++*count;
        CALL(SoundSetIterator_Increment, &first);
    } while (first != last);
}

GAME_EMPTY_INIT(0x55fda0, Tree_StaticInit5)
