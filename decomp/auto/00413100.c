#include "../pixels.h"

typedef uint32_t U_413100;
#define NIL_413100 (GAME_VAR(U_413100 *, ADDR(DwordMap_Nil)))

/* A node is five dwords: left, parent, right, value and colour; tree[1] is the head sentinel. */
static void RotL_413100(U_413100 *tree, U_413100 *node, U_413100 *lock) {
    U_413100 *pivot, *head, *parent;
    CALL(CritSec_Enter, lock);
    pivot = (U_413100 *)node[2];
    node[2] = pivot[0];
    if ((U_413100 *)pivot[0] != NIL_413100) ((U_413100 *)pivot[0])[1] = (U_413100)node;
    pivot[1] = node[1];
    head = (U_413100 *)tree[1];
    if (node == (U_413100 *)head[1]) {
        head[1] = (U_413100)pivot;
    } else {
        parent = (U_413100 *)node[1];
        if (node == (U_413100 *)parent[0]) parent[0] = (U_413100)pivot;
        else parent[2] = (U_413100)pivot;
    }
    pivot[0] = (U_413100)node;
    node[1] = (U_413100)pivot;
    CALL_THIS(AT_CritSec_Leave, lock);
}

static void RotR_413100(U_413100 *tree, U_413100 *node, U_413100 *lock) {
    U_413100 *pivot, *head, *parent;
    CALL(CritSec_Enter, lock);
    pivot = (U_413100 *)node[0];
    node[0] = pivot[2];
    if ((U_413100 *)pivot[2] != NIL_413100) ((U_413100 *)pivot[2])[1] = (U_413100)node;
    pivot[1] = node[1];
    head = (U_413100 *)tree[1];
    if (node == (U_413100 *)head[1]) {
        head[1] = (U_413100)pivot;
    } else {
        parent = (U_413100 *)node[1];
        if (node == (U_413100 *)parent[2]) parent[2] = (U_413100)pivot;
        else parent[0] = (U_413100)pivot;
    }
    pivot[2] = (U_413100)node;
    node[1] = (U_413100)pivot;
    CALL_THIS(AT_CritSec_Leave, lock);
}

/* red-black tree (std::map/set) erase(iterator): unlinks node, rebalances, frees it, returns iterator in *out */
GAME_FN(0x413100, THISCALL, U_413100 *, DwordMap_EraseNode, (U_413100 *self, U_413100 *out, U_413100 *pos)) {
    U_413100 searchLock = 0, treeLock = 0, lock = 0;
    U_413100 *node = pos;
    U_413100 *freed = node;
    U_413100 *child, *other, *head, *parent, *temp;

    CALL(DwordMap_Next, &pos);
    CALL(CritSec_Enter, &lock);

    child = (U_413100 *)node[0];
    if (child == NIL_413100) {
        child = (U_413100 *)node[2];
        goto simple;
    }
    other = (U_413100 *)node[2];
    if (other == NIL_413100) goto simple;

    CALL(CritSec_Enter, &searchLock);
    {
        U_413100 *e = (U_413100 *)other[0];
        while (e != NIL_413100) { other = e; e = (U_413100 *)other[0]; }
    }
    CALL_THIS(AT_CritSec_Leave, &searchLock);
    child = (U_413100 *)other[2];
    freed = other;
    if (other == node) goto simple;

    ((U_413100 *)node[0])[1] = (U_413100)other;
    other[0] = node[0];
    if (other == (U_413100 *)node[2]) {
        child[1] = (U_413100)other;
    } else {
        child[1] = other[1];
        ((U_413100 *)other[1])[0] = (U_413100)child;
        other[2] = node[2];
        ((U_413100 *)node[2])[1] = (U_413100)other;
    }
    head = (U_413100 *)self[1];
    if ((U_413100 *)head[1] == node) {
        head[1] = (U_413100)other;
    } else {
        parent = (U_413100 *)node[1];
        if ((U_413100 *)parent[0] == node) parent[0] = (U_413100)other;
        else parent[2] = (U_413100)other;
    }
    freed = node;
    other[1] = node[1];
    {
        U_413100 c = other[4];
        other[4] = node[4];
        node[4] = c;
    }
    goto fixup;

simple:
    child[1] = freed[1];
    head = (U_413100 *)self[1];
    if ((U_413100 *)head[1] == node) {
        head[1] = (U_413100)child;
    } else {
        parent = (U_413100 *)node[1];
        if ((U_413100 *)parent[0] == node) parent[0] = (U_413100)child;
        else parent[2] = (U_413100)child;
    }
    head = (U_413100 *)self[1];
    if ((U_413100 *)head[0] == node) {
        if ((U_413100 *)node[2] == NIL_413100) {
            head[0] = node[1];
        } else {
            CALL(CritSec_Enter, &treeLock);
            other = child;
            {
                U_413100 *e = (U_413100 *)child[0];
                while (e != NIL_413100) { other = e; e = (U_413100 *)other[0]; }
            }
            CALL_THIS(AT_CritSec_Leave, &treeLock);
            head = (U_413100 *)self[1];
            head[0] = (U_413100)other;
        }
    }
    head = (U_413100 *)self[1];
    if ((U_413100 *)head[2] == node) {
        if ((U_413100 *)node[0] == NIL_413100) {
            head[2] = node[1];
        } else {
            CALL(CritSec_Enter, &treeLock);
            other = child;
            {
                U_413100 *e = (U_413100 *)child[2];
                while (e != NIL_413100) { other = e; e = (U_413100 *)other[2]; }
            }
            CALL_THIS(AT_CritSec_Leave, &treeLock);
            head = (U_413100 *)self[1];
            head[2] = (U_413100)other;
        }
    }

fixup:
    if (freed[4] == 1) {
        while (child != (U_413100 *)((U_413100 *)self[1])[1] && child[4] == 1) {
            parent = (U_413100 *)child[1];
            if (child == (U_413100 *)parent[0]) {
                other = (U_413100 *)parent[2];
                if (other[4] == 0) {
                    other[4] = 1;
                    ((U_413100 *)child[1])[4] = 0;
                    RotL_413100(self, (U_413100 *)child[1], &treeLock);
                    other = (U_413100 *)((U_413100 *)child[1])[2];
                }
                if (((U_413100 *)other[0])[4] == 1 && ((U_413100 *)other[2])[4] == 1) {
                    other[4] = 0;
                    child = (U_413100 *)child[1];
                    continue;
                }
                if (((U_413100 *)other[2])[4] == 1) {
                    ((U_413100 *)other[0])[4] = 1;
                    other[4] = 0;
                    RotR_413100(self, other, &treeLock);
                    other = (U_413100 *)((U_413100 *)child[1])[2];
                }
                other[4] = ((U_413100 *)child[1])[4];
                ((U_413100 *)child[1])[4] = 1;
                ((U_413100 *)other[2])[4] = 1;
                RotL_413100(self, (U_413100 *)child[1], &treeLock);
                break;
            } else {
                other = (U_413100 *)parent[0];
                if (other[4] == 0) {
                    other[4] = 1;
                    ((U_413100 *)child[1])[4] = 0;
                    RotR_413100(self, (U_413100 *)child[1], &treeLock);
                    other = (U_413100 *)((U_413100 *)child[1])[0];
                }
                if (((U_413100 *)other[2])[4] == 1 && ((U_413100 *)other[0])[4] == 1) {
                    other[4] = 0;
                    child = (U_413100 *)child[1];
                    continue;
                }
                if (((U_413100 *)other[0])[4] == 1) {
                    ((U_413100 *)other[2])[4] = 1;
                    other[4] = 0;
                    RotL_413100(self, other, &treeLock);
                    other = (U_413100 *)((U_413100 *)child[1])[0];
                }
                other[4] = ((U_413100 *)child[1])[4];
                ((U_413100 *)child[1])[4] = 1;
                ((U_413100 *)other[0])[4] = 1;
                RotR_413100(self, (U_413100 *)child[1], &treeLock);
                break;
            }
        }
        child[4] = 1;
    }
    CALL(Mem_Free, freed);
    self[3] = self[3] - 1;
    *out = (U_413100)pos;
    CALL_THIS(AT_CritSec_Leave, &lock);
    return out;
}
