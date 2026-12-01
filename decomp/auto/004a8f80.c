#include "../decomp.h"

/* Blits the back-buffer surface (optionally clipped to a rect, with a scroll offset) to the primary surface */
GAME_FN(0x4a8f80, THISCALL, uint32_t, Display_Present_4a8f80, (uint8_t *self, int32_t *rc)) {
    int32_t bias = 0;
    int32_t R[4], D[4], P[2];
    int32_t A[4], B[4], C[4], E[4], Q[4];
    uint32_t fx[25];
    uint32_t src, dstobj, surf2;
    int32_t i, t;

#define VT(n) ((*(uint32_t **)dstobj)[n])

    if (FIELD(uint8_t, self, 0x230) != 0) bias = FIELD(int32_t, self, 0x1b8);
    dstobj = CALL_THIS(0x4ac0f0, self + 0x20);
    if (dstobj == 0) return 0;
    if (FIELD(int32_t, self, 0x94) == 2) {
        src = (uint32_t)(self + 0xa0);
        CALL_THIS(0x4ad9c0, src, self + 0x120, 0, 0, 0, 0, 0);
    } else {
        src = (uint32_t)(self + 0x120);
    }
    surf2 = CALL_THIS(0x4ac0f0, src);
    if (surf2 == 0) return 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), R, 0, bias, FIELD(int32_t, self, 0x10), FIELD(int32_t, self, 0x14));
    if (rc != 0) {
        if ((rc[3] | rc[2] | rc[1] | rc[0]) == 0) return (uint32_t)rc[0];
    }
    if (FIELD(int32_t, self, 0x1ac) == 0 && FIELD(int32_t, self, 0x1b0) == 0) {
        if ((uint8_t)CALL_CDECL(0x494030) != 0) {
            if (rc != 0) {
                R[0] = rc[0]; R[1] = rc[1]; R[2] = rc[2]; R[3] = rc[3];
                if (rc[1] < bias) R[1] = bias;
            }
            return CALL_STD(VT(7), dstobj, R[0], R[1], surf2, R, 0x10);
        }
        P[0] = 0; P[1] = 0;
        CALL_STD(GAME_VAR(uint32_t, 0x5da28c), FIELD(uint32_t, self, 0x1b4), P);
        if (rc != 0) {
            R[0] = rc[0]; R[2] = rc[2]; R[3] = rc[3];
            R[1] = rc[1];
            if (rc[1] < bias) R[1] = bias;
        }
        D[0] = R[0]; D[1] = R[1]; D[2] = R[2]; D[3] = R[3];
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), D, P[0], P[1]);
        return CALL_STD(VT(5), dstobj, D, surf2, R, 0x1000000, 0);
    }
    if (rc == 0) {
        int32_t v;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), D, 0, bias, FIELD(int32_t, self, 0x10), FIELD(int32_t, self, 0x14));
        v = FIELD(int32_t, self, 0x1ac);
        if (v > 0) {
            R[2] = R[2] - v;
            D[0] = D[0] + v;
        } else {
            R[0] = R[0] - v;
            D[2] = D[2] + v;
        }
        v = FIELD(int32_t, self, 0x1b0);
        if (v > 0) {
            R[3] = R[3] - v;
            D[1] = D[1] + v;
        } else {
            R[1] = R[1] - v;
            D[3] = D[3] + v;
        }
        t = D[1];
        if (bias != 0 && D[1] > 0) t = bias;
        for (i = 0; i < 25; i++) fx[i] = 0;
        fx[0] = 100;
        fx[20] = CALL_THIS(0x4ac1f0, src);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), A, 0, bias, FIELD(int32_t, self, 0x10), t);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), B, 0, D[1], D[0], D[3]);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), C, D[2], D[1], FIELD(int32_t, self, 0x10), D[3]);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), E, 0, D[3], FIELD(int32_t, self, 0x10), FIELD(int32_t, self, 0x14));
        if ((uint8_t)CALL_CDECL(0x494030) != 0) {
            CALL_STD(VT(5), dstobj, A, 0, 0, 0x1000400, fx);
            CALL_STD(VT(7), dstobj, D[0], D[1], surf2, R, 0x10);
            CALL_STD(VT(5), dstobj, B, 0, 0, 0x1000400, fx);
            CALL_STD(VT(5), dstobj, C, 0, 0, 0x1000400, fx);
            return CALL_STD(VT(5), dstobj, E, 0, 0, 0x1000400, fx);
        }
        P[0] = 0; P[1] = 0;
        CALL_STD(GAME_VAR(uint32_t, 0x5da28c), FIELD(uint32_t, self, 0x1b4), P);
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), A, P[0], P[1]);
        CALL_STD(VT(5), dstobj, A, 0, 0, 0x1000400, fx);
        Q[0] = D[0]; Q[1] = D[1]; Q[2] = D[2]; Q[3] = D[3];
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), Q, P[0], P[1]);
        CALL_STD(VT(5), dstobj, Q, surf2, R, 0x1000000, 0);
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), B, P[0], P[1]);
        CALL_STD(VT(5), dstobj, B, 0, 0, 0x1000400, fx);
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), C, P[0], P[1]);
        CALL_STD(VT(5), dstobj, C, 0, 0, 0x1000400, fx);
        CALL_STD(GAME_VAR(uint32_t, 0x5da288), E, P[0], P[1]);
        return CALL_STD(VT(5), dstobj, E, 0, 0, 0x1000400, fx);
    }
    R[0] = rc[0]; R[1] = rc[1]; R[2] = rc[2]; R[3] = rc[3];
    D[0] = rc[0]; D[1] = rc[1]; D[2] = rc[2]; D[3] = rc[3];
    if ((uint8_t)CALL_CDECL(0x494030) != 0) {
        int32_t x = FIELD(int32_t, self, 0x1ac);
        int32_t y = FIELD(int32_t, self, 0x1b0);
        int32_t ex, ey, d;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), Q, 0, bias, FIELD(int32_t, self, 0x10), FIELD(int32_t, self, 0x14));
        ex = x - R[0] + R[2];
        ey = y - R[1] + R[3];
        if (ex < Q[0]) return (uint32_t)ex;
        if (ey < Q[1]) return (uint32_t)ex;
        if (x >= Q[2]) return (uint32_t)ex;
        if (y >= Q[3]) return (uint32_t)ex;
        d = Q[0] - x;
        if (d > 0) { R[0] += d; x = Q[0]; }
        d = Q[1] - y;
        if (d > 0) { R[1] += d; y = Q[1]; }
        ex -= Q[2];
        if (ex > 0) R[2] -= ex;
        ey -= Q[3];
        if (ey > 0) R[3] -= ey;
        if (R[2] <= R[0]) return (uint32_t)R[0];
        if (R[3] <= R[1]) return (uint32_t)R[3];
        return CALL_STD(VT(7), dstobj, x, y, surf2, R, 0x10);
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da288), D, FIELD(int32_t, self, 0x1ac), FIELD(int32_t, self, 0x1b0));
    if (bias != 0) {
        int32_t top = D[1];
        if (bias > top) {
            D[1] = bias;
            R[1] = R[1] + (bias - top);
        }
    }
    P[0] = 0; P[1] = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da28c), FIELD(uint32_t, self, 0x1b4), P);
    CALL_STD(GAME_VAR(uint32_t, 0x5da288), D, P[0], P[1]);
    return CALL_STD(VT(5), dstobj, D, surf2, R, 0x1000000, 0);
#undef VT
}
