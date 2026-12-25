#include "../pixels.h"

/* red-black tree node insert + rebalance (std::map/set _Insert); returns out */
GAME_FN(0x412e00, THISCALL, uint32_t *, DwordMap_InsertAt, (uint32_t *self, uint32_t *out, uint32_t flag, uint32_t *y, uint32_t *key)) {
    uint32_t lock[4];
    uint32_t lock2[4];
    uint32_t *node, *x, *parent, *grandparent, *uncle, *sibling, *head;

    CALL(CritSec_Enter, lock);
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)y;
    node[4] = 0;
    node[0] = DwordMap_Nil;
    node[2] = DwordMap_Nil;
    CALL(Vector_ConstructDword, node + 3, key);
    self[3] += 1;

    if (y == (uint32_t *)self[1] || flag != DwordMap_Nil || *key < y[3]) {
        y[0] = (uint32_t)node;
        head = (uint32_t *)self[1];
        if (y == head) {
            head[1] = (uint32_t)node;
            ((uint32_t *)self[1])[2] = (uint32_t)node;
        } else if (y == (uint32_t *)head[0]) {
            head[0] = (uint32_t)node;
        }
    } else {
        y[2] = (uint32_t)node;
        head = (uint32_t *)self[1];
        if (y == (uint32_t *)head[2]) head[2] = (uint32_t)node;
    }

    x = node;
    if (x != (uint32_t *)((uint32_t *)self[1])[1]) {
        do {
            parent = (uint32_t *)x[1];
            if (parent[4] != 0) break;
            grandparent = (uint32_t *)parent[1];
            if (parent == (uint32_t *)grandparent[0]) {
                uncle = (uint32_t *)grandparent[2];
                if (uncle[4] == 0) {
                    parent[4] = 1;
                    uncle[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    uint32_t *pivot;
                    if (x == (uint32_t *)parent[2]) {
                        /* the new node hangs inward: rotate left at the parent first */
                        CALL(CritSec_Enter, lock2);
                        x = parent;
                        sibling = (uint32_t *)x[2];
                        x[2] = sibling[0];
                        if (sibling[0] != DwordMap_Nil) ((uint32_t *)sibling[0])[1] = (uint32_t)x;
                        sibling[1] = x[1];
                        head = (uint32_t *)self[1];
                        if (x == (uint32_t *)head[1]) {
                            head[1] = (uint32_t)sibling;
                        } else {
                            uint32_t *up = (uint32_t *)x[1];
                            if (x == (uint32_t *)up[0]) up[0] = (uint32_t)sibling;
                            else up[2] = (uint32_t)sibling;
                        }
                        sibling[0] = (uint32_t)x;
                        x[1] = (uint32_t)sibling;
                        CALL_THIS(AT_CritSec_Leave, lock2);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    grandparent = (uint32_t *)((uint32_t *)x[1])[1];
                    CALL(CritSec_Enter, lock2);
                    pivot = (uint32_t *)grandparent[0];
                    grandparent[0] = pivot[2];
                    if (pivot[2] != DwordMap_Nil) ((uint32_t *)pivot[2])[1] = (uint32_t)grandparent;
                    pivot[1] = grandparent[1];
                    head = (uint32_t *)self[1];
                    if (grandparent == (uint32_t *)head[1]) {
                        head[1] = (uint32_t)pivot;
                    } else {
                        uint32_t *up = (uint32_t *)grandparent[1];
                        if (grandparent == (uint32_t *)up[2]) up[2] = (uint32_t)pivot;
                        else up[0] = (uint32_t)pivot;
                    }
                    pivot[2] = (uint32_t)grandparent;
                    grandparent[1] = (uint32_t)pivot;
                    CALL_THIS(AT_CritSec_Leave, lock2);
                }
            } else {
                uncle = (uint32_t *)grandparent[0];
                if (uncle[4] == 0) {
                    parent[4] = 1;
                    uncle[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    uint32_t *pivot;
                    if (x == (uint32_t *)parent[0]) {
                        /* mirror case: rotate right at the parent first */
                        CALL(CritSec_Enter, lock2);
                        x = parent;
                        sibling = (uint32_t *)x[0];
                        x[0] = sibling[2];
                        if (sibling[2] != DwordMap_Nil) ((uint32_t *)sibling[2])[1] = (uint32_t)x;
                        sibling[1] = x[1];
                        head = (uint32_t *)self[1];
                        if (x == (uint32_t *)head[1]) {
                            head[1] = (uint32_t)sibling;
                        } else {
                            uint32_t *up = (uint32_t *)x[1];
                            if (x == (uint32_t *)up[2]) up[2] = (uint32_t)sibling;
                            else up[0] = (uint32_t)sibling;
                        }
                        sibling[2] = (uint32_t)x;
                        x[1] = (uint32_t)sibling;
                        CALL_THIS(AT_CritSec_Leave, lock2);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    grandparent = (uint32_t *)((uint32_t *)x[1])[1];
                    CALL(CritSec_Enter, lock2);
                    pivot = (uint32_t *)grandparent[2];
                    grandparent[2] = pivot[0];
                    if (pivot[0] != DwordMap_Nil) ((uint32_t *)pivot[0])[1] = (uint32_t)grandparent;
                    pivot[1] = grandparent[1];
                    head = (uint32_t *)self[1];
                    if (grandparent == (uint32_t *)head[1]) {
                        head[1] = (uint32_t)pivot;
                    } else {
                        uint32_t *up = (uint32_t *)grandparent[1];
                        if (grandparent == (uint32_t *)up[0]) up[0] = (uint32_t)pivot;
                        else up[2] = (uint32_t)pivot;
                    }
                    pivot[0] = (uint32_t)grandparent;
                    grandparent[1] = (uint32_t)pivot;
                    CALL_THIS(AT_CritSec_Leave, lock2);
                }
            }
        } while (x != (uint32_t *)((uint32_t *)self[1])[1]);
    }

    ((uint32_t *)((uint32_t *)self[1])[1])[4] = 1;
    out[0] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, lock);
    return out;
}
