#include "../pixels.h"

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
