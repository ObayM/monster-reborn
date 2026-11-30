#include "../decomp.h"

/* std::map-style red-black tree node insert (_Insert): link new node under `node`, then rebalance */
static void rbRotL_4acc60(uint32_t *tree, uint32_t *x, uint32_t *lk) {
    uint32_t *nil;
    uint32_t *r;
    uint32_t *p;
    CALL_THIS(0x5c1e2d, lk);
    r = (uint32_t *)x[2];
    x[2] = r[0];
    nil = GAME_VAR(uint32_t *, 0x5f6d88);
    if ((uint32_t *)r[0] != nil) ((uint32_t *)r[0])[1] = (uint32_t)x;
    r[1] = x[1];
    if (x == (uint32_t *)((uint32_t *)tree[1])[1]) {
        ((uint32_t *)tree[1])[1] = (uint32_t)r;
    } else {
        p = (uint32_t *)x[1];
        if (x == (uint32_t *)p[0]) p[0] = (uint32_t)r;
        else p[2] = (uint32_t)r;
    }
    r[0] = (uint32_t)x;
    x[1] = (uint32_t)r;
    CALL_THIS(0x5c1ec9, lk);
}

static void rbRotR_4acc60(uint32_t *tree, uint32_t *x, uint32_t *lk) {
    uint32_t *nil;
    uint32_t *l;
    uint32_t *p;
    CALL_THIS(0x5c1e2d, lk);
    l = (uint32_t *)x[0];
    x[0] = l[2];
    nil = GAME_VAR(uint32_t *, 0x5f6d88);
    if ((uint32_t *)l[2] != nil) ((uint32_t *)l[2])[1] = (uint32_t)x;
    l[1] = x[1];
    if (x == (uint32_t *)((uint32_t *)tree[1])[1]) {
        ((uint32_t *)tree[1])[1] = (uint32_t)l;
    } else {
        p = (uint32_t *)x[1];
        if (x == (uint32_t *)p[2]) p[2] = (uint32_t)l;
        else p[0] = (uint32_t)l;
    }
    l[2] = (uint32_t)x;
    x[1] = (uint32_t)l;
    CALL_THIS(0x5c1ec9, lk);
}

GAME_FN(0x4acc60, THISCALL, uint32_t *, RbTree_Insert_4acc60, (uint32_t *tree, uint32_t *out, uint32_t flag, uint32_t *node, uint32_t *key)) {
    uint32_t lkOuter = 0, lkA = 0, lkB = 0;
    uint32_t *n, *x, *p, *gp, *y, *head;

    CALL_THIS(0x5c1e2d, &lkOuter);
    n = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    n[1] = (uint32_t)node;
    n[4] = 0;
    n[0] = GAME_VAR(uint32_t, 0x5f6d88);
    n[2] = GAME_VAR(uint32_t, 0x5f6d88);
    CALL_CDECL(0x4138d0, (uint32_t)(n + 3), (uint32_t)key);
    tree[3] = tree[3] + 1;

    if (node == (uint32_t *)tree[1] || flag != GAME_VAR(uint32_t, 0x5f6d88) || *key < node[3]) {
        node[0] = (uint32_t)n;
        head = (uint32_t *)tree[1];
        if (node == head) {
            head[1] = (uint32_t)n;
            ((uint32_t *)tree[1])[2] = (uint32_t)n;
        } else if (node == (uint32_t *)head[0]) {
            head[0] = (uint32_t)n;
        }
    } else {
        node[2] = (uint32_t)n;
        head = (uint32_t *)tree[1];
        if (node == (uint32_t *)head[2]) head[2] = (uint32_t)n;
    }

    x = n;
    if (n != (uint32_t *)((uint32_t *)tree[1])[1]) {
        do {
            p = (uint32_t *)x[1];
            if (p[4] != 0) break;
            gp = (uint32_t *)p[1];
            if (p == (uint32_t *)gp[0]) {
                y = (uint32_t *)gp[2];
                if (y[4] == 0) {
                    p[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if (x == (uint32_t *)p[2]) {
                        x = p;
                        rbRotL_4acc60(tree, x, &lkA);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    rbRotR_4acc60(tree, (uint32_t *)((uint32_t *)x[1])[1], &lkB);
                }
            } else {
                y = (uint32_t *)gp[0];
                if (y[4] == 0) {
                    p[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if (x == (uint32_t *)p[0]) {
                        x = p;
                        rbRotR_4acc60(tree, x, &lkA);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    rbRotL_4acc60(tree, (uint32_t *)((uint32_t *)x[1])[1], &lkB);
                }
            }
        } while (x != (uint32_t *)((uint32_t *)tree[1])[1]);
    }

    ((uint32_t *)((uint32_t *)tree[1])[1])[4] = 1;
    out[0] = (uint32_t)n;
    CALL_THIS(0x5c1ec9, &lkOuter);
    return out;
}
