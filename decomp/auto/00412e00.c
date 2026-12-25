#include "../decomp.h"

/* red-black tree node insert + rebalance (std::map/set _Insert); returns out */
GAME_FN(0x412e00, THISCALL, uint32_t *, RBTree_Insert_412e00, (uint32_t *self, uint32_t *out, uint32_t flag, uint32_t *y, uint32_t *key)) {
    uint32_t lk[4];
    uint32_t lk2[4];
    uint32_t *nil = (uint32_t *)GAME_VAR(uint32_t, 0x5f2fc0);
    uint32_t *node, *x, *p, *g, *u, *r, *head;
    (void)nil;

    CALL(CritSec_Enter, lk);
    node = (uint32_t *)CALL(new_54a1d0, 0x14);
    node[1] = (uint32_t)y;
    node[4] = 0;
    node[0] = GAME_VAR(uint32_t, 0x5f2fc0);
    node[2] = GAME_VAR(uint32_t, 0x5f2fc0);
    CALL(sub_4138d0, node + 3, key);
    self[3] = self[3] + 1;

    if (y == (uint32_t *)self[1] || flag != GAME_VAR(uint32_t, 0x5f2fc0) || *key < y[3]) {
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
            p = (uint32_t *)x[1];
            if (p[4] != 0) break;
            g = (uint32_t *)p[1];
            if (p == (uint32_t *)g[0]) {
                u = (uint32_t *)g[2];
                if (u[4] == 0) {
                    p[4] = 1;
                    u[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    uint32_t *l;
                    if (x == (uint32_t *)p[2]) {
                        CALL(CritSec_Enter, lk2);
                        x = p;
                        r = (uint32_t *)x[2];
                        x[2] = r[0];
                        if (r[0] != GAME_VAR(uint32_t, 0x5f2fc0)) ((uint32_t *)r[0])[1] = (uint32_t)x;
                        r[1] = x[1];
                        head = (uint32_t *)self[1];
                        if (x == (uint32_t *)head[1]) {
                            head[1] = (uint32_t)r;
                        } else {
                            uint32_t *xp = (uint32_t *)x[1];
                            if (x == (uint32_t *)xp[0]) xp[0] = (uint32_t)r;
                            else xp[2] = (uint32_t)r;
                        }
                        r[0] = (uint32_t)x;
                        x[1] = (uint32_t)r;
                        CALL_THIS(AT_sub_5c1ec9, lk2);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    g = (uint32_t *)((uint32_t *)x[1])[1];
                    CALL(CritSec_Enter, lk2);
                    l = (uint32_t *)g[0];
                    g[0] = l[2];
                    if (l[2] != GAME_VAR(uint32_t, 0x5f2fc0)) ((uint32_t *)l[2])[1] = (uint32_t)g;
                    l[1] = g[1];
                    head = (uint32_t *)self[1];
                    if (g == (uint32_t *)head[1]) {
                        head[1] = (uint32_t)l;
                    } else {
                        uint32_t *gp = (uint32_t *)g[1];
                        if (g == (uint32_t *)gp[2]) gp[2] = (uint32_t)l;
                        else gp[0] = (uint32_t)l;
                    }
                    l[2] = (uint32_t)g;
                    g[1] = (uint32_t)l;
                    CALL_THIS(AT_sub_5c1ec9, lk2);
                }
            } else {
                u = (uint32_t *)g[0];
                if (u[4] == 0) {
                    p[4] = 1;
                    u[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    uint32_t *l;
                    if (x == (uint32_t *)p[0]) {
                        CALL(CritSec_Enter, lk2);
                        x = p;
                        r = (uint32_t *)x[0];
                        x[0] = r[2];
                        if (r[2] != GAME_VAR(uint32_t, 0x5f2fc0)) ((uint32_t *)r[2])[1] = (uint32_t)x;
                        r[1] = x[1];
                        head = (uint32_t *)self[1];
                        if (x == (uint32_t *)head[1]) {
                            head[1] = (uint32_t)r;
                        } else {
                            uint32_t *xp = (uint32_t *)x[1];
                            if (x == (uint32_t *)xp[2]) xp[2] = (uint32_t)r;
                            else xp[0] = (uint32_t)r;
                        }
                        r[2] = (uint32_t)x;
                        x[1] = (uint32_t)r;
                        CALL_THIS(AT_sub_5c1ec9, lk2);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    g = (uint32_t *)((uint32_t *)x[1])[1];
                    CALL(CritSec_Enter, lk2);
                    l = (uint32_t *)g[2];
                    g[2] = l[0];
                    if (l[0] != GAME_VAR(uint32_t, 0x5f2fc0)) ((uint32_t *)l[0])[1] = (uint32_t)g;
                    l[1] = g[1];
                    head = (uint32_t *)self[1];
                    if (g == (uint32_t *)head[1]) {
                        head[1] = (uint32_t)l;
                    } else {
                        uint32_t *gp = (uint32_t *)g[1];
                        if (g == (uint32_t *)gp[0]) gp[0] = (uint32_t)l;
                        else gp[2] = (uint32_t)l;
                    }
                    l[0] = (uint32_t)g;
                    g[1] = (uint32_t)l;
                    CALL_THIS(AT_sub_5c1ec9, lk2);
                }
            }
        } while (x != (uint32_t *)((uint32_t *)self[1])[1]);
    }

    ((uint32_t *)((uint32_t *)self[1])[1])[4] = 1;
    out[0] = (uint32_t)node;
    CALL_THIS(AT_sub_5c1ec9, lk);
    return out;
}
