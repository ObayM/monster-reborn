#include "../decomp.h"

#define VT_489490(o, i) (((uint32_t *)(uintptr_t)*(uint32_t *)(o))[i])

static uint32_t Ent_489490(uint8_t *self, int32_t i) {
    return *(uint32_t *)(FIELD(uint8_t *, self, 0x84) + i * 8 + 4);
}

static void Setup_489490(uint8_t *self, int32_t *tmp) {
    uint8_t *esi = self + 0x24;
    uint8_t *o = FIELD(uint8_t *, self, 0x74);
    CALL_THIS(VT_489490(o, 0), o, (uint32_t)(uintptr_t)tmp);
    CALL_THIS(VT_489490(esi, 2), esi, (uint32_t)*tmp, 0xffffffff);
    FIELD(int32_t *, self, 0x4c)[*tmp] = 0;
}

/* draws one step of an animated effect through the renderer's vtable, then bumps the frame counter */
GAME_FN(0x489490, THISCALL, uint32_t, sub_489490, (uint8_t *self, uint8_t *R, int32_t sel, int32_t mode)) {
    uint8_t *T;
    int32_t k, tmp, val;

    if (sel >= -1 && sel % 100 < 5) {
        k = 7;
    } else if (sel >= -2 && sel % 100 < 10) {
        k = 0xe;
        sel -= 5;
    } else {
        int32_t sel2 = sel - 10;
        int32_t v;
        T = FIELD(uint8_t *, self, 0x2c);
        v = FIELD(int32_t, T, 0x114);
        if (FIELD(int32_t, self, 0x10) == 9) {
            mode = 0x100 - ((FIELD(uint32_t, self, 0x18) & 8) != 0);
        }
        if (mode == 0x100) {
            tmp = 0x22;
            Setup_489490(self, &tmp);
            CALL_THIS(VT_489490(R, 3), R, Ent_489490(self, tmp), v / 1000, v % 1000, 0, 0, 0);
            if (sel2 >= 0 && sel2 < 2) {
                int32_t w, w0;
                tmp = sel2 + 0x23;
                T = FIELD(uint8_t *, self, 0x2c);
                w0 = FIELD(int32_t, T, tmp * 8 + 4);
                w = w0 + FIELD(int32_t, T, 0x114);
                Setup_489490(self, &tmp);
                CALL_THIS(VT_489490(R, 3), R, Ent_489490(self, tmp), w / 1000, w % 1000, 0, 0, 0);
            }
        } else {
            tmp = 0x22;
            Setup_489490(self, &tmp);
            CALL_THIS(VT_489490(R, 6), R, Ent_489490(self, tmp), v / 1000, v % 1000, mode, 0, 0, 0);
        }
        FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x1c) + 1;
        return FIELD(uint32_t, self, 0x1c);
    }

    T = FIELD(uint8_t *, self, 0x2c);
    val = FIELD(int32_t, T, k * 8 + 4);

    if (mode == 0x100) {
        tmp = k;
        Setup_489490(self, &tmp);
        CALL_THIS(VT_489490(R, 3), R, Ent_489490(self, tmp), val / 1000, val % 1000, 0, 0, 0);
        if (sel >= 0 && sel < 5) {
            int32_t id, val2, q1, p3;
            int32_t r[4];
            uint8_t *p;
            id = (int32_t)FIELD(uint32_t, (uint8_t *)0x5dbd78, ((FIELD(uint32_t, self, 0x1c) / 3) % 10) * 4) + k + 1;
            if (FIELD(int32_t, self, 0x10) == 9) {
                id = (int32_t)((~FIELD(uint32_t, self, 0x18) >> 4) & 1) + k + 5;
            }
            T = FIELD(uint8_t *, self, 0x2c);
            val2 = FIELD(int32_t, T, k * 8 + 0xc);
            tmp = id;
            Setup_489490(self, &tmp);
            p = (uint8_t *)(uintptr_t)Ent_489490(self, tmp) + 0x18;
            r[0] = FIELD(int32_t, p, 0);
            r[2] = FIELD(int32_t, p, 8);
            p3 = FIELD(int32_t, p, 0xc);
            q1 = (int32_t)((uint32_t)p3 * (uint32_t)sel) / 5;
            r[1] = q1;
            r[3] = p3 / 5 + q1;
            tmp = id;
            Setup_489490(self, &tmp);
            CALL_THIS(VT_489490(R, 3), R, Ent_489490(self, tmp), val2 / 1000, val2 % 1000 + q1,
                      (uint32_t)(uintptr_t)r, 0, 0);
        }
    } else {
        tmp = k;
        Setup_489490(self, &tmp);
        CALL_THIS(VT_489490(R, 6), R, Ent_489490(self, tmp), val / 1000, val % 1000, mode, 0, 0, 0);
    }

    if (k == 0xe && FIELD(int32_t, self, 0x10) != 5 && FIELD(int32_t, self, 0x10) != 6 && mode == 0x100) {
        int32_t A, c2, c3, m, n, X, Y, s;
        uint32_t f18;

        A = (int32_t)(GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2;
        c3 = (int32_t)GAME_VAR(uint8_t, 0xa54db3) + A;
        m = c3 < 9 ? c3 : 9;
        c2 = (int32_t)GAME_VAR(uint8_t, 0xa54db2) + A;
        n = m - (c3 > c2 ? 1 : 0);
        T = FIELD(uint8_t *, self, 0x2c);
        X = FIELD(int32_t, T, 0xdc);
        Y = FIELD(int32_t, T, 0xe4);
        if (n > 0) {
            int32_t Xr = X % 1000;
            int32_t Xq = X / 1000;
            int32_t cnt = n;
            do {
                tmp = 0x1b;
                Setup_489490(self, &tmp);
                CALL_THIS(VT_489490(R, 0x13), R, Ent_489490(self, tmp), Xq, Xr, 0, 0, 0);
                Xq += Y;
                cnt--;
            } while (cnt != 0);
        }

        f18 = FIELD(uint32_t, self, 0x18);
        s = (int32_t)(f18 * 4);
        if (s > 0x100) s = 0x100;
        if (FIELD(int32_t, self, 0x10) != 3) s = 0x100;
        A = (int32_t)(GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2;
        c2 = (int32_t)GAME_VAR(uint8_t, 0xa54db2) + A;
        c3 = (int32_t)GAME_VAR(uint8_t, 0xa54db3) + A;

        if (c3 < c2) {
            int32_t id2 = (int32_t)((~f18 >> 4) & 1) + 0x1c;
            int32_t W = FIELD(int32_t, (uint8_t *)0xa52ee8, ((s / 2) & 0x1ff) * 4);
            int32_t D, Xr, Xq, Cc, Z;
            tmp = id2;
            Setup_489490(self, &tmp);
            D = 0x100 - s;
            Xr = X % 1000;
            Xq = X / 1000;
            Cc = ((0x10000 - W) >> 12) + Xr;
            CALL_THIS(VT_489490(R, 0x12), R, Ent_489490(self, tmp), Xq + Y * n, Cc, D, 0, 0, 0);
            T = FIELD(uint8_t *, self, 0x2c);
            Z = FIELD(int32_t, T, 0x104);
            tmp = 0x20;
            Setup_489490(self, &tmp);
            CALL_THIS(VT_489490(R, 0x12), R, Ent_489490(self, tmp), Z / 1000 + D / 2, Z % 1000, s, 0, 0, 0);
            FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x1c) + 1;
            return FIELD(uint32_t, self, 0x1c);
        }
        if (c3 > c2) {
            int32_t id4 = 0x1b;
            int32_t V, Vs, Xr, Xq, Z2;
            if ((int32_t)f18 < 0x100) id4 = (int32_t)((~f18 >> 4) & 1) + 0x1e;
            V = FIELD(int32_t, (uint8_t *)0xa52ee8, ((s - 0x80) & 0x1ff) * 4);
            tmp = id4;
            Setup_489490(self, &tmp);
            Vs = V >> 13;
            Xr = X % 1000;
            Xq = X / 1000;
            CALL_THIS(VT_489490(R, 0x12), R, Ent_489490(self, tmp), Xq + Y * n, Xr - Vs, s, 0, 0, 0);
            T = FIELD(uint8_t *, self, 0x2c);
            Z2 = FIELD(int32_t, T, 0x10c);
            tmp = 0x21;
            Setup_489490(self, &tmp);
            CALL_THIS(VT_489490(R, 0x12), R, Ent_489490(self, tmp), Z2 / 1000 + (0x100 - s) / 2, Z2 % 1000, s, 0, 0, 0);
            FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x1c) + 1;
            return FIELD(uint32_t, self, 0x1c);
        }
    }

    FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x1c) + 1;
    return FIELD(uint32_t, self, 0x1c);
}
