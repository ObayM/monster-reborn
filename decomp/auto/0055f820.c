#include "../decomp.h"

/* MSVC6 STL red-black tree: insert node (key *key) under parent `par`, rebalance, store iterator in *out */
static void RB_RotL_55f820(uint32_t *self, uint32_t *x) {
    uint32_t lk[2];
    uint32_t *y, *h;
    CALL_THIS(0x5c1e2d, lk);
    y = (uint32_t *)x[2];
    x[2] = y[0];
    if (y[0] != GAME_VAR(uint32_t, 0xa53708)) ((uint32_t *)y[0])[1] = (uint32_t)x;
    y[1] = x[1];
    h = (uint32_t *)self[1];
    if ((uint32_t)x == h[1]) {
        h[1] = (uint32_t)y;
    } else {
        uint32_t *p = (uint32_t *)x[1];
        if ((uint32_t)x == p[0]) p[0] = (uint32_t)y;
        else p[2] = (uint32_t)y;
    }
    y[0] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(0x5c1ec9, lk);
}

static void RB_RotR_55f820(uint32_t *self, uint32_t *x) {
    uint32_t lk[2];
    uint32_t *y, *h;
    CALL_THIS(0x5c1e2d, lk);
    y = (uint32_t *)x[0];
    x[0] = y[2];
    if (y[2] != GAME_VAR(uint32_t, 0xa53708)) ((uint32_t *)y[2])[1] = (uint32_t)x;
    y[1] = x[1];
    h = (uint32_t *)self[1];
    if ((uint32_t)x == h[1]) {
        h[1] = (uint32_t)y;
    } else {
        uint32_t *p = (uint32_t *)x[1];
        if ((uint32_t)x == p[2]) p[2] = (uint32_t)y;
        else p[0] = (uint32_t)y;
    }
    y[2] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(0x5c1ec9, lk);
}

GAME_FN(0x55f820, THISCALL, uint32_t *, RBTree_InsertNode_55f820, (uint32_t *self, uint32_t *out, uint32_t flag, uint32_t *par, uint32_t *key)) {
    uint32_t outer[2];
    uint32_t *n, *x, *h;
    CALL_THIS(0x5c1e2d, outer);
    n = (uint32_t *)CALL_CDECL(0x54a1d0, 0x14);
    n[1] = (uint32_t)par;
    n[4] = 0;
    n[0] = GAME_VAR(uint32_t, 0xa53708);
    n[2] = GAME_VAR(uint32_t, 0xa53708);
    CALL_CDECL(0x4138d0, n + 3, key);
    self[3] = self[3] + 1;
    if (par == (uint32_t *)self[1] || flag != GAME_VAR(uint32_t, 0xa53708) || *key < par[3]) {
        par[0] = (uint32_t)n;
        h = (uint32_t *)self[1];
        if (par == h) {
            h[1] = (uint32_t)n;
            ((uint32_t *)self[1])[2] = (uint32_t)n;
        } else if ((uint32_t)par == h[0]) {
            h[0] = (uint32_t)n;
        }
    } else {
        par[2] = (uint32_t)n;
        h = (uint32_t *)self[1];
        if (par == (uint32_t *)h[2]) h[2] = (uint32_t)n;
    }
    x = n;
    if ((uint32_t)x != ((uint32_t *)self[1])[1]) {
        do {
            uint32_t *p = (uint32_t *)x[1];
            uint32_t *g, *y;
            if (p[4] != 0) break;
            g = (uint32_t *)p[1];
            if ((uint32_t)p == g[0]) {
                y = (uint32_t *)g[2];
                if (y[4] == 0) {
                    p[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if ((uint32_t)x == p[2]) {
                        x = p;
                        RB_RotL_55f820(self, x);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    RB_RotR_55f820(self, (uint32_t *)((uint32_t *)x[1])[1]);
                }
            } else {
                y = (uint32_t *)g[0];
                if (y[4] == 0) {
                    p[4] = 1;
                    y[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    x = (uint32_t *)((uint32_t *)x[1])[1];
                } else {
                    if ((uint32_t)x == p[0]) {
                        x = p;
                        RB_RotR_55f820(self, x);
                    }
                    ((uint32_t *)x[1])[4] = 1;
                    ((uint32_t *)((uint32_t *)x[1])[1])[4] = 0;
                    RB_RotL_55f820(self, (uint32_t *)((uint32_t *)x[1])[1]);
                }
            }
        } while ((uint32_t)x != ((uint32_t *)self[1])[1]);
    }
    ((uint32_t *)((uint32_t *)self[1])[1])[4] = 1;
    *out = (uint32_t)n;
    CALL_THIS(0x5c1ec9, outer);
    return out;
}
