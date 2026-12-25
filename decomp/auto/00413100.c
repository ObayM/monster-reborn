#include "../decomp.h"

typedef uint32_t U_413100;
#define NIL_413100 (GAME_VAR(U_413100 *, ADDR(DwordMap_Nil)))

static void RotL_413100(U_413100 *tree, U_413100 *s, U_413100 *g) {
    U_413100 *t, *h, *p;
    CALL(CritSec_Enter, g);
    t = (U_413100 *)s[2];
    s[2] = t[0];
    if ((U_413100 *)t[0] != NIL_413100) ((U_413100 *)t[0])[1] = (U_413100)s;
    t[1] = s[1];
    h = (U_413100 *)tree[1];
    if (s == (U_413100 *)h[1]) {
        h[1] = (U_413100)t;
    } else {
        p = (U_413100 *)s[1];
        if (s == (U_413100 *)p[0]) p[0] = (U_413100)t;
        else p[2] = (U_413100)t;
    }
    t[0] = (U_413100)s;
    s[1] = (U_413100)t;
    CALL_THIS(AT_CritSec_Leave, g);
}

static void RotR_413100(U_413100 *tree, U_413100 *s, U_413100 *g) {
    U_413100 *t, *h, *p;
    CALL(CritSec_Enter, g);
    t = (U_413100 *)s[0];
    s[0] = t[2];
    if ((U_413100 *)t[2] != NIL_413100) ((U_413100 *)t[2])[1] = (U_413100)s;
    t[1] = s[1];
    h = (U_413100 *)tree[1];
    if (s == (U_413100 *)h[1]) {
        h[1] = (U_413100)t;
    } else {
        p = (U_413100 *)s[1];
        if (s == (U_413100 *)p[2]) p[2] = (U_413100)t;
        else p[0] = (U_413100)t;
    }
    t[2] = (U_413100)s;
    s[1] = (U_413100)t;
    CALL_THIS(AT_CritSec_Leave, g);
}

/* red-black tree (std::map/set) erase(iterator): unlinks node, rebalances, frees it, returns iterator in *out */
GAME_FN(0x413100, THISCALL, U_413100 *, DwordMap_EraseNode, (U_413100 *self, U_413100 *out, U_413100 *param_3)) {
    U_413100 l18 = 0, l1c = 0, l20 = 0;
    U_413100 *z = param_3;
    U_413100 *lc = z;
    U_413100 *x, *y, *h, *p, *t;

    CALL(DwordMap_Next, &param_3);
    CALL(CritSec_Enter, &l20);

    x = (U_413100 *)z[0];
    if (x == NIL_413100) {
        x = (U_413100 *)z[2];
        goto simple;
    }
    y = (U_413100 *)z[2];
    if (y == NIL_413100) goto simple;

    CALL(CritSec_Enter, &l18);
    {
        U_413100 *e = (U_413100 *)y[0];
        while (e != NIL_413100) { y = e; e = (U_413100 *)y[0]; }
    }
    CALL_THIS(AT_CritSec_Leave, &l18);
    x = (U_413100 *)y[2];
    lc = y;
    if (y == z) goto simple;

    ((U_413100 *)z[0])[1] = (U_413100)y;
    y[0] = z[0];
    if (y == (U_413100 *)z[2]) {
        x[1] = (U_413100)y;
    } else {
        x[1] = y[1];
        ((U_413100 *)y[1])[0] = (U_413100)x;
        y[2] = z[2];
        ((U_413100 *)z[2])[1] = (U_413100)y;
    }
    h = (U_413100 *)self[1];
    if ((U_413100 *)h[1] == z) {
        h[1] = (U_413100)y;
    } else {
        p = (U_413100 *)z[1];
        if ((U_413100 *)p[0] == z) p[0] = (U_413100)y;
        else p[2] = (U_413100)y;
    }
    lc = z;
    y[1] = z[1];
    {
        U_413100 c = y[4];
        y[4] = z[4];
        z[4] = c;
    }
    goto fixup;

simple:
    x[1] = lc[1];
    h = (U_413100 *)self[1];
    if ((U_413100 *)h[1] == z) {
        h[1] = (U_413100)x;
    } else {
        p = (U_413100 *)z[1];
        if ((U_413100 *)p[0] == z) p[0] = (U_413100)x;
        else p[2] = (U_413100)x;
    }
    h = (U_413100 *)self[1];
    if ((U_413100 *)h[0] == z) {
        if ((U_413100 *)z[2] == NIL_413100) {
            h[0] = z[1];
        } else {
            CALL(CritSec_Enter, &l1c);
            y = x;
            {
                U_413100 *e = (U_413100 *)x[0];
                while (e != NIL_413100) { y = e; e = (U_413100 *)y[0]; }
            }
            CALL_THIS(AT_CritSec_Leave, &l1c);
            h = (U_413100 *)self[1];
            h[0] = (U_413100)y;
        }
    }
    h = (U_413100 *)self[1];
    if ((U_413100 *)h[2] == z) {
        if ((U_413100 *)z[0] == NIL_413100) {
            h[2] = z[1];
        } else {
            CALL(CritSec_Enter, &l1c);
            y = x;
            {
                U_413100 *e = (U_413100 *)x[2];
                while (e != NIL_413100) { y = e; e = (U_413100 *)y[2]; }
            }
            CALL_THIS(AT_CritSec_Leave, &l1c);
            h = (U_413100 *)self[1];
            h[2] = (U_413100)y;
        }
    }

fixup:
    if (lc[4] == 1) {
        while (x != (U_413100 *)((U_413100 *)self[1])[1] && x[4] == 1) {
            p = (U_413100 *)x[1];
            if (x == (U_413100 *)p[0]) {
                y = (U_413100 *)p[2];
                if (y[4] == 0) {
                    y[4] = 1;
                    ((U_413100 *)x[1])[4] = 0;
                    RotL_413100(self, (U_413100 *)x[1], &l1c);
                    y = (U_413100 *)((U_413100 *)x[1])[2];
                }
                if (((U_413100 *)y[0])[4] == 1 && ((U_413100 *)y[2])[4] == 1) {
                    y[4] = 0;
                    x = (U_413100 *)x[1];
                    continue;
                }
                if (((U_413100 *)y[2])[4] == 1) {
                    ((U_413100 *)y[0])[4] = 1;
                    y[4] = 0;
                    RotR_413100(self, y, &l1c);
                    y = (U_413100 *)((U_413100 *)x[1])[2];
                }
                y[4] = ((U_413100 *)x[1])[4];
                ((U_413100 *)x[1])[4] = 1;
                ((U_413100 *)y[2])[4] = 1;
                RotL_413100(self, (U_413100 *)x[1], &l1c);
                break;
            } else {
                y = (U_413100 *)p[0];
                if (y[4] == 0) {
                    y[4] = 1;
                    ((U_413100 *)x[1])[4] = 0;
                    RotR_413100(self, (U_413100 *)x[1], &l1c);
                    y = (U_413100 *)((U_413100 *)x[1])[0];
                }
                if (((U_413100 *)y[2])[4] == 1 && ((U_413100 *)y[0])[4] == 1) {
                    y[4] = 0;
                    x = (U_413100 *)x[1];
                    continue;
                }
                if (((U_413100 *)y[0])[4] == 1) {
                    ((U_413100 *)y[2])[4] = 1;
                    y[4] = 0;
                    RotL_413100(self, y, &l1c);
                    y = (U_413100 *)((U_413100 *)x[1])[0];
                }
                y[4] = ((U_413100 *)x[1])[4];
                ((U_413100 *)x[1])[4] = 1;
                ((U_413100 *)y[0])[4] = 1;
                RotR_413100(self, (U_413100 *)x[1], &l1c);
                break;
            }
        }
        x[4] = 1;
    }
    CALL(Mem_Free, lc);
    self[3] = self[3] - 1;
    *out = (U_413100)param_3;
    CALL_THIS(AT_CritSec_Leave, &l20);
    return out;
}
