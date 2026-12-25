#include "../decomp.h"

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
