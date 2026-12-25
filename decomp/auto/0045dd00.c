#include "../decomp.h"

/* red-black tree node insert + rebalance (std::map/set _Insert), returns iterator in *out */
static void RB_RotL_45dd00(uint32_t *self, uint32_t *x) {
    uint32_t g = 0;
    uint32_t nil = GAME_VAR(uint32_t, 0x5f3338);
    uint32_t *r;
    (void)nil;
    CALL(CritSec_Enter, &g);
    r = (uint32_t *)x[2];
    x[2] = r[0];
    if (r[0] != GAME_VAR(uint32_t, 0x5f3338)) ((uint32_t *)r[0])[1] = (uint32_t)x;
    r[1] = x[1];
    if ((uint32_t)x == ((uint32_t *)self[1])[1]) {
        ((uint32_t *)self[1])[1] = (uint32_t)r;
    } else if ((uint32_t)x == ((uint32_t *)x[1])[0]) {
        ((uint32_t *)x[1])[0] = (uint32_t)r;
    } else {
        ((uint32_t *)x[1])[2] = (uint32_t)r;
    }
    r[0] = (uint32_t)x;
    x[1] = (uint32_t)r;
    CALL_THIS(AT_sub_5c1ec9, &g);
}

static void RB_RotR_45dd00(uint32_t *self, uint32_t *x) {
    uint32_t g = 0;
    uint32_t *l;
    CALL(CritSec_Enter, &g);
    l = (uint32_t *)x[0];
    x[0] = l[2];
    if (l[2] != GAME_VAR(uint32_t, 0x5f3338)) ((uint32_t *)l[2])[1] = (uint32_t)x;
    l[1] = x[1];
    if ((uint32_t)x == ((uint32_t *)self[1])[1]) {
        ((uint32_t *)self[1])[1] = (uint32_t)l;
    } else if ((uint32_t)x == ((uint32_t *)x[1])[2]) {
        ((uint32_t *)x[1])[2] = (uint32_t)l;
    } else {
        ((uint32_t *)x[1])[0] = (uint32_t)l;
    }
    l[2] = (uint32_t)x;
    x[1] = (uint32_t)l;
    CALL_THIS(AT_sub_5c1ec9, &g);
}

GAME_FN(0x45dd00, THISCALL, uint32_t *, RBTree_Insert_45dd00, (uint32_t *self, uint32_t *out, uint32_t hint, uint32_t *par, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t *p, *x, *head, *parent, *gp, *y;
    CALL(CritSec_Enter, &guard);
    p = (uint32_t *)CALL(new_54a1d0, 0x14);
    p[1] = (uint32_t)par;
    p[4] = 0;
    p[0] = GAME_VAR(uint32_t, 0x5f3338);
    p[2] = GAME_VAR(uint32_t, 0x5f3338);
    CALL(sub_4138d0, p + 3, key);
    self[3] = self[3] + 1;
    if (par == (uint32_t *)self[1] || hint != GAME_VAR(uint32_t, 0x5f3338) || *key < par[3]) {
        par[0] = (uint32_t)p;
        head = (uint32_t *)self[1];
        if (par == head) {
            head[1] = (uint32_t)p;
            ((uint32_t *)self[1])[2] = (uint32_t)p;
        } else if (par == (uint32_t *)head[0]) {
            head[0] = (uint32_t)p;
        }
    } else {
        par[2] = (uint32_t)p;
        head = (uint32_t *)self[1];
        if (par == (uint32_t *)head[2]) head[2] = (uint32_t)p;
    }
    x = p;
    if (x != (uint32_t *)((uint32_t *)self[1])[1]) {
        do {
            parent = (uint32_t *)x[1];
            if (parent[4] != 0) break;
            gp = (uint32_t *)parent[1];
            if (parent == (uint32_t *)gp[0]) {
                y = (uint32_t *)gp[2];
                if (y[4] == 0) {
                    parent[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if (x == (uint32_t *)parent[2]) {
                        x = parent;
                        RB_RotL_45dd00(self, x);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    RB_RotR_45dd00(self, (uint32_t *)((uint32_t *)x[1])[1]);
                }
            } else {
                y = (uint32_t *)gp[0];
                if (y[4] == 0) {
                    parent[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if (x == (uint32_t *)parent[0]) {
                        x = parent;
                        RB_RotR_45dd00(self, x);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    RB_RotL_45dd00(self, (uint32_t *)((uint32_t *)x[1])[1]);
                }
            }
        } while (x != (uint32_t *)((uint32_t *)self[1])[1]);
    }
    ((uint32_t *)((uint32_t *)self[1])[1])[4] = 1;
    out[0] = (uint32_t)p;
    CALL_THIS(AT_sub_5c1ec9, &guard);
    return out;
}
