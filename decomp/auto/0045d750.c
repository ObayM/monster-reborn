#include "../decomp.h"

typedef uint32_t U45d750;
#define NIL45d750 (GAME_VAR(U45d750, ADDR(ObjectSet_Nil)))

static void rotL_45d750(U45d750 *self, U45d750 *x) {
    U45d750 slot;
    U45d750 *y;
    CALL(CritSec_Enter, &slot);
    y = (U45d750 *)x[2];
    x[2] = y[0];
    if (y[0] != NIL45d750) ((U45d750 *)y[0])[1] = (U45d750)x;
    y[1] = x[1];
    U45d750 *head = (U45d750 *)self[1];   /* read after the stores above */
    if (x == (U45d750 *)head[1]) {
        head[1] = (U45d750)y;
    } else {
        U45d750 *p = (U45d750 *)x[1];
        if (x == (U45d750 *)p[0]) p[0] = (U45d750)y;
        else p[2] = (U45d750)y;
    }
    y[0] = (U45d750)x;
    x[1] = (U45d750)y;
    CALL(CritSec_Leave);
}

static void rotR_45d750(U45d750 *self, U45d750 *x) {
    U45d750 slot;
    U45d750 *y;
    CALL(CritSec_Enter, &slot);
    y = (U45d750 *)x[0];
    x[0] = y[2];
    if (y[2] != NIL45d750) ((U45d750 *)y[2])[1] = (U45d750)x;
    y[1] = x[1];
    U45d750 *head = (U45d750 *)self[1];   /* read after the stores above */
    if (x == (U45d750 *)head[1]) {
        head[1] = (U45d750)y;
    } else {
        U45d750 *p = (U45d750 *)x[1];
        if (x == (U45d750 *)p[2]) p[2] = (U45d750)y;
        else p[0] = (U45d750)y;
    }
    y[2] = (U45d750)x;
    x[1] = (U45d750)y;
    CALL(CritSec_Leave);
}

/* red-black tree (std::map/set) erase of one node; writes the iterator to *ret and returns ret */
GAME_FN(0x45d750, THISCALL, U45d750 *, ObjectSet_EraseNode, (U45d750 *self, U45d750 *ret, U45d750 *it)) {
    U45d750 lockOuter, lockA;
    U45d750 *node, *x, *esi, *local1c, *head;

    node = it;
    CALL(ObjectSet_NextNode, &it);
    local1c = node;
    CALL(CritSec_Enter, &lockOuter);
    x = (U45d750 *)node[0];
    if (x == (U45d750 *)NIL45d750) {
        x = (U45d750 *)node[2];
        goto A;
    }
    esi = (U45d750 *)node[2];
    if (esi == (U45d750 *)NIL45d750) goto A;
    CALL(CritSec_Enter, &lockA);
    {
        U45d750 e = esi[0];
        if (e != NIL45d750) {
            do {
                esi = (U45d750 *)e;
                e = esi[0];
            } while (e != NIL45d750);
        }
    }
    CALL(CritSec_Leave);
    x = (U45d750 *)esi[2];
    local1c = esi;
    if (esi == node) goto A;
    ((U45d750 *)node[0])[1] = (U45d750)esi;
    esi[0] = node[0];
    if (esi == (U45d750 *)node[2]) {
        x[1] = (U45d750)esi;
    } else {
        x[1] = esi[1];
        ((U45d750 *)esi[1])[0] = (U45d750)x;
        esi[2] = node[2];
        ((U45d750 *)node[2])[1] = (U45d750)esi;
    }
    head = (U45d750 *)self[1];
    if (head[1] == (U45d750)node) {
        head[1] = (U45d750)esi;
    } else {
        U45d750 *p = (U45d750 *)node[1];
        if (p[0] == (U45d750)node) p[0] = (U45d750)esi;
        else p[2] = (U45d750)esi;
    }
    local1c = node;
    esi[1] = node[1];
    {
        U45d750 c = node[4];
        U45d750 d = esi[4];
        esi[4] = c;
        node[4] = d;
    }
    goto C;

A:
    x[1] = local1c[1];
    head = (U45d750 *)self[1];
    if (head[1] == (U45d750)node) {
        head[1] = (U45d750)x;
    } else {
        U45d750 *p = (U45d750 *)node[1];
        if (p[0] == (U45d750)node) p[0] = (U45d750)x;
        else p[2] = (U45d750)x;
    }
    head = (U45d750 *)self[1];
    if (head[0] == (U45d750)node) {
        if (node[2] == NIL45d750) {
            head[0] = node[1];
        } else {
            U45d750 e;
            esi = x;
            CALL(CritSec_Enter, &lockA);
            e = x[0];
            if (e != NIL45d750) {
                do {
                    esi = (U45d750 *)e;
                    e = esi[0];
                } while (e != NIL45d750);
            }
            CALL(CritSec_Leave);
            ((U45d750 *)self[1])[0] = (U45d750)esi;
        }
    }
    head = (U45d750 *)self[1];
    if (head[2] == (U45d750)node) {
        if (node[0] == NIL45d750) {
            head[2] = node[1];
        } else {
            U45d750 e;
            esi = x;
            CALL(CritSec_Enter, &lockA);
            e = x[2];
            if (e != NIL45d750) {
                do {
                    esi = (U45d750 *)e;
                    e = esi[2];
                } while (e != NIL45d750);
            }
            CALL(CritSec_Leave);
            ((U45d750 *)self[1])[2] = (U45d750)esi;
        }
    }

C:
    if (local1c[4] == 1) {
        head = (U45d750 *)self[1];
        if (x != (U45d750 *)head[1]) {
            while (x[4] == 1) {
                U45d750 *par = (U45d750 *)x[1];
                if (x == (U45d750 *)par[0]) {
                    esi = (U45d750 *)par[2];
                    if (esi[4] == 0) {
                        esi[4] = 1;
                        ((U45d750 *)x[1])[4] = 0;
                        rotL_45d750(self, (U45d750 *)x[1]);
                        esi = (U45d750 *)((U45d750 *)x[1])[2];
                    }
                    if (!(((U45d750 *)esi[0])[4] == 1 && ((U45d750 *)esi[2])[4] == 1)) {
                        if (((U45d750 *)esi[2])[4] == 1) {
                            ((U45d750 *)esi[0])[4] = 1;
                            esi[4] = 0;
                            rotR_45d750(self, esi);
                            esi = (U45d750 *)((U45d750 *)x[1])[2];
                        }
                        esi[4] = ((U45d750 *)x[1])[4];
                        ((U45d750 *)x[1])[4] = 1;
                        ((U45d750 *)esi[2])[4] = 1;
                        rotL_45d750(self, (U45d750 *)x[1]);
                        break;
                    }
                } else {
                    esi = (U45d750 *)par[0];
                    if (esi[4] == 0) {
                        esi[4] = 1;
                        ((U45d750 *)x[1])[4] = 0;
                        rotR_45d750(self, (U45d750 *)x[1]);
                        esi = (U45d750 *)((U45d750 *)x[1])[0];
                    }
                    if (!(((U45d750 *)esi[2])[4] == 1 && ((U45d750 *)esi[0])[4] == 1)) {
                        if (((U45d750 *)esi[0])[4] == 1) {
                            ((U45d750 *)esi[2])[4] = 1;
                            esi[4] = 0;
                            rotL_45d750(self, esi);
                            esi = (U45d750 *)((U45d750 *)x[1])[0];
                        }
                        esi[4] = ((U45d750 *)x[1])[4];
                        ((U45d750 *)x[1])[4] = 1;
                        ((U45d750 *)esi[0])[4] = 1;
                        rotR_45d750(self, (U45d750 *)x[1]);
                        break;
                    }
                }
                esi[4] = 0;
                x = (U45d750 *)x[1];
                if (x == (U45d750 *)((U45d750 *)self[1])[1]) break;
            }
        }
        x[4] = 1;
    }
    CALL(Mem_Free, local1c);
    self[3] = self[3] - 1;
    *ret = (U45d750)it;
    CALL(CritSec_Leave);
    return ret;
}
