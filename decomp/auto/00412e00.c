#include "../pixels.h"

/* words of a red-black tree node. The head's parent is the root, its left and right the first and last node */
enum { NODE_LEFT, NODE_PARENT, NODE_RIGHT, NODE_VALUE, NODE_BLACK };
/* words of the tree */
enum { TREE_HEAD = 1, TREE_SIZE = 3 };

#define NODE(word) ((uint32_t *)(word))

static void RotateLeft(uint32_t *tree, uint32_t *node, uint32_t *lock)
{
    CALL(CritSec_Enter, lock);
    uint32_t *child = NODE(node[NODE_RIGHT]);
    node[NODE_RIGHT] = child[NODE_LEFT];
    if (child[NODE_LEFT] != DwordMap_Nil)
        NODE(child[NODE_LEFT])[NODE_PARENT] = (uint32_t)node;
    child[NODE_PARENT] = node[NODE_PARENT];
    uint32_t *head = NODE(tree[TREE_HEAD]);
    if (node == NODE(head[NODE_PARENT])) {
        head[NODE_PARENT] = (uint32_t)child;
    } else {
        uint32_t *up = NODE(node[NODE_PARENT]);
        if (node == NODE(up[NODE_LEFT]))
            up[NODE_LEFT] = (uint32_t)child;
        else
            up[NODE_RIGHT] = (uint32_t)child;
    }
    child[NODE_LEFT] = (uint32_t)node;
    node[NODE_PARENT] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void RotateRight(uint32_t *tree, uint32_t *node, uint32_t *lock)
{
    CALL(CritSec_Enter, lock);
    uint32_t *child = NODE(node[NODE_LEFT]);
    node[NODE_LEFT] = child[NODE_RIGHT];
    if (child[NODE_RIGHT] != DwordMap_Nil)
        NODE(child[NODE_RIGHT])[NODE_PARENT] = (uint32_t)node;
    child[NODE_PARENT] = node[NODE_PARENT];
    uint32_t *head = NODE(tree[TREE_HEAD]);
    if (node == NODE(head[NODE_PARENT])) {
        head[NODE_PARENT] = (uint32_t)child;
    } else {
        uint32_t *up = NODE(node[NODE_PARENT]);
        if (node == NODE(up[NODE_RIGHT]))
            up[NODE_RIGHT] = (uint32_t)child;
        else
            up[NODE_LEFT] = (uint32_t)child;
    }
    child[NODE_RIGHT] = (uint32_t)node;
    node[NODE_PARENT] = (uint32_t)child;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* red-black tree node insert + rebalance (std::map/set _Insert); returns out */
GAME_FN(0x412e00, THISCALL, uint32_t *, DwordMap_InsertAt,
        (uint32_t *self, uint32_t *out, uint32_t flag, uint32_t *where, uint32_t *key)) {
    uint32_t lock[4];
    uint32_t rotate_lock[4];
    CALL(CritSec_Enter, lock);
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[NODE_PARENT] = (uint32_t)where;
    node[NODE_BLACK] = 0;
    node[NODE_LEFT] = DwordMap_Nil;
    node[NODE_RIGHT] = DwordMap_Nil;
    CALL(Vector_ConstructDword, &node[NODE_VALUE], key);
    self[TREE_SIZE] += 1;

    if (where == NODE(self[TREE_HEAD]) || flag != DwordMap_Nil || *key < where[NODE_VALUE]) {
        where[NODE_LEFT] = (uint32_t)node;
        uint32_t *head = NODE(self[TREE_HEAD]);
        if (where == head) {
            head[NODE_PARENT] = (uint32_t)node;
            NODE(self[TREE_HEAD])[NODE_RIGHT] = (uint32_t)node;
        } else if (where == NODE(head[NODE_LEFT])) {
            head[NODE_LEFT] = (uint32_t)node;
        }
    } else {
        where[NODE_RIGHT] = (uint32_t)node;
        uint32_t *head = NODE(self[TREE_HEAD]);
        if (where == NODE(head[NODE_RIGHT]))
            head[NODE_RIGHT] = (uint32_t)node;
    }

    uint32_t *x = node;
    while (x != NODE(NODE(self[TREE_HEAD])[NODE_PARENT])) {
        uint32_t *parent = NODE(x[NODE_PARENT]);
        if (parent[NODE_BLACK] != 0)
            break;
        uint32_t *grandparent = NODE(parent[NODE_PARENT]);
        if (parent == NODE(grandparent[NODE_LEFT])) {
            uint32_t *uncle = NODE(grandparent[NODE_RIGHT]);
            if (uncle[NODE_BLACK] == 0) {
                parent[NODE_BLACK] = 1;
                uncle[NODE_BLACK] = 1;
                NODE(NODE(x[NODE_PARENT])[NODE_PARENT])[NODE_BLACK] = 0;
                x = NODE(NODE(x[NODE_PARENT])[NODE_PARENT]);
            } else {
                if (x == NODE(parent[NODE_RIGHT])) {
                    x = parent;
                    RotateLeft(self, x, rotate_lock);
                }
                NODE(x[NODE_PARENT])[NODE_BLACK] = 1;
                NODE(NODE(x[NODE_PARENT])[NODE_PARENT])[NODE_BLACK] = 0;
                RotateRight(self, NODE(NODE(x[NODE_PARENT])[NODE_PARENT]), rotate_lock);
            }
        } else {
            uint32_t *uncle = NODE(grandparent[NODE_LEFT]);
            if (uncle[NODE_BLACK] == 0) {
                parent[NODE_BLACK] = 1;
                uncle[NODE_BLACK] = 1;
                NODE(NODE(x[NODE_PARENT])[NODE_PARENT])[NODE_BLACK] = 0;
                x = NODE(NODE(x[NODE_PARENT])[NODE_PARENT]);
            } else {
                if (x == NODE(parent[NODE_LEFT])) {
                    x = parent;
                    RotateRight(self, x, rotate_lock);
                }
                NODE(x[NODE_PARENT])[NODE_BLACK] = 1;
                NODE(NODE(x[NODE_PARENT])[NODE_PARENT])[NODE_BLACK] = 0;
                RotateLeft(self, NODE(NODE(x[NODE_PARENT])[NODE_PARENT]), rotate_lock);
            }
        }
    }

    NODE(NODE(self[TREE_HEAD])[NODE_PARENT])[NODE_BLACK] = 1;
    out[0] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}
