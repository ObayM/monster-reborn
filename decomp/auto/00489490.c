#include "../decomp.h"

static uint32_t Vt489490(uint32_t obj, uint32_t idx) {
    uint32_t vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, idx * 4);
}

static uint32_t Ent489490(uint8_t *self, uint32_t idx) {
    uint32_t arr = FIELD(uint32_t, self, 0x84);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)arr, idx * 8 + 4);
}

static int32_t Sar32_489490(int32_t v, uint32_t n) {
    uint32_t u = (uint32_t)v;
    if (n == 0) return v;
    if (u & 0x80000000u) {
        return (int32_t)((u >> n) | (~0u << (32u - n)));
    }
    return (int32_t)(u >> n);
}

static uint32_t Setup489490(uint8_t *self, uint8_t *slot) {
    uint32_t o = FIELD(uint32_t, self, 0x74);
    CALL_THIS(Vt489490(o, 0), o, (uint32_t)(uintptr_t)slot);
    uint32_t idx = FIELD(uint32_t, slot, 0);
    uint32_t obj = (uint32_t)(uintptr_t)(self + 0x24);
    uint32_t rv = CALL_THIS(Vt489490(obj, 2), obj, idx, 0xffffffffu);
    idx = FIELD(uint32_t, slot, 0);
    uint32_t arr = FIELD(uint32_t, self, 0x4c);
    FIELD(uint32_t, (uint8_t *)(uintptr_t)arr, idx * 4) = 0;
    return rv;
}

static uint32_t Bump489490(uint8_t *self) {
    uint32_t v = FIELD(uint32_t, self, 0x1c) + 1;
    FIELD(uint32_t, self, 0x1c) = v;
    return v;
}

/* draws one step of an animated effect through the renderer's vtable, then bumps the frame counter */
GAME_FN(0x489490, THISCALL, uint32_t, sub_489490, (uint8_t *self, uint32_t R, int32_t sel, uint32_t mode)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t k = 0;
    int normal = 0;

    FIELD(uint32_t, F, 0x1c) = (uint32_t)(uintptr_t)self;

    int32_t s0 = (int32_t)FIELD(uint32_t, F, 0x38);
    if (s0 >= -1 && (s0 % 100) < 5) {
        k = 7;
        FIELD(uint32_t, F, 0x18) = k;
        normal = 1;
    } else if (s0 >= -2 && (s0 % 100) < 10) {
        k = 0xe;
        s0 -= 5;
        FIELD(uint32_t, F, 0x18) = k;
        FIELD(uint32_t, F, 0x38) = (uint32_t)s0;
        normal = 1;
    }

    if (!normal) {
        uint8_t *T = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
        uint32_t type = FIELD(uint32_t, self, 0x10);
        int32_t sel2 = sel - 10;
        uint32_t v = FIELD(uint32_t, T, 0x114);
        FIELD(uint32_t, F, 0x38) = v;

        if (type == 9) {
            uint32_t flag = FIELD(uint32_t, self, 0x18);
            uint32_t m = (flag & 8u) ? 0xffu : 0x100u;
            FIELD(uint32_t, F, 0x3c) = m;
        }

        uint32_t curmode = FIELD(uint32_t, F, 0x3c);
        if (curmode == 0x100) {
            FIELD(uint32_t, F, 0x3c) = 0x22;
            Setup489490(self, F + 0x3c);
            uint32_t idx = FIELD(uint32_t, F, 0x3c);
            uint32_t entry = Ent489490(self, idx);
            int32_t vv = (int32_t)v;
            FIELD(uint32_t, F, 0x38) = Vt489490(R, 0);
            CALL_THIS(Vt489490(R, 3), R, entry,
                      (uint32_t)(vv / 1000), (uint32_t)(vv % 1000), 0, 0, 0);

            if (sel2 >= 0 && sel2 < 2) {
                uint8_t *T2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
                uint32_t key = (uint32_t)(sel2 + 0x23);
                FIELD(uint32_t, F, 0x3c) = key;
                uint32_t w0 = FIELD(uint32_t, T2, key * 8 + 4);
                uint32_t w = w0 + FIELD(uint32_t, T2, 0x114);

                Setup489490(self, F + 0x3c);
                uint32_t idx2 = FIELD(uint32_t, F, 0x3c);
                uint32_t entry2 = Ent489490(self, idx2);
                int32_t wv = (int32_t)w;
                CALL_THIS(Vt489490(R, 3), R, entry2,
                          (uint32_t)(wv / 1000), (uint32_t)(wv % 1000), 0, 0, 0);
            }
        } else {
            FIELD(uint32_t, F, 0x38) = 0x22;
            Setup489490(self, F + 0x38);
            uint32_t idx = FIELD(uint32_t, F, 0x38);
            uint32_t entry = Ent489490(self, idx);
            int32_t vv = (int32_t)v;
            CALL_THIS(Vt489490(R, 6), R, entry,
                      (uint32_t)(vv / 1000), (uint32_t)(vv % 1000), curmode, 0, 0, 0);
        }
        goto done;
    }

    {
        uint8_t *T = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
        uint32_t mode_now = FIELD(uint32_t, F, 0x3c);
        uint32_t val = FIELD(uint32_t, T, k * 8 + 4);
        FIELD(uint32_t, F, 0x10) = val;

        if (mode_now == 0x100) {
            FIELD(uint32_t, F, 0x14) = k;
            Setup489490(self, F + 0x14);
            uint32_t idx = FIELD(uint32_t, F, 0x14);
            uint32_t entry = Ent489490(self, idx);
            int32_t val_s = (int32_t)val;

            FIELD(uint32_t, F, 0x34) = Vt489490(R, 0);
            CALL_THIS(Vt489490(R, 3), R, entry,
                      (uint32_t)(val_s / 1000), (uint32_t)(val_s % 1000), 0, 0, 0);

            int32_t cur_sel = (int32_t)FIELD(uint32_t, F, 0x38);
            if (cur_sel >= 0 && cur_sel < 5) {
                uint32_t counter = FIELD(uint32_t, self, 0x1c);
                uint32_t q3 = counter / 3;
                uint32_t rem10 = q3 % 10;
                int32_t tbl = FIELD(int32_t, (uint8_t *)0x5dbd78, rem10 * 4);
                int32_t id = tbl + (int32_t)k + 1;
                if (FIELD(int32_t, self, 0x10) == 9) {
                    uint32_t flag = FIELD(uint32_t, self, 0x18);
                    int32_t bit = (int32_t)(((~flag) >> 4) & 1u);
                    id = bit + (int32_t)k + 5;
                }
                FIELD(uint32_t, F, 0x14) = (uint32_t)id;
                FIELD(uint32_t, F, 0x34) = (uint32_t)id;

                uint32_t val2 = FIELD(uint32_t, T, k * 8 + 0xc);
                FIELD(uint32_t, F, 0x10) = val2;

                Setup489490(self, F + 0x34);
                uint32_t idx2 = FIELD(uint32_t, F, 0x34);
                uint32_t src = Ent489490(self, idx2) + 0x18;

                int32_t p3 = FIELD(int32_t, (uint8_t *)(uintptr_t)src, 0xc);
                int32_t prod = (int32_t)((uint32_t)p3 * (uint32_t)cur_sel);
                int32_t q5 = prod / 5;
                int32_t p3d5 = p3 / 5;
                int32_t r3 = (int32_t)((uint32_t)q5 + (uint32_t)p3d5);

                FIELD(uint32_t, F, 0x20) = FIELD(uint32_t, (uint8_t *)(uintptr_t)src, 0);
                FIELD(uint32_t, F, 0x24) = (uint32_t)q5;
                FIELD(uint32_t, F, 0x28) = FIELD(uint32_t, (uint8_t *)(uintptr_t)src, 8);
                FIELD(uint32_t, F, 0x2c) = (uint32_t)r3;

                FIELD(uint32_t, F, 0x34) = FIELD(uint32_t, F, 0x14);
                Setup489490(self, F + 0x34);
                uint32_t idx3 = FIELD(uint32_t, F, 0x34);
                uint32_t entry3 = Ent489490(self, idx3);

                int32_t val2_s = (int32_t)FIELD(uint32_t, F, 0x10);
                uint32_t rem_sum = (uint32_t)(val2_s % 1000) + FIELD(uint32_t, F, 0x24);
                CALL_THIS(Vt489490(R, 3), R, entry3,
                          (uint32_t)(val2_s / 1000), rem_sum,
                          (uint32_t)(uintptr_t)(F + 0x20), 0, 0);
            }
        } else {
            FIELD(uint32_t, F, 0x38) = k;
            Setup489490(self, F + 0x38);
            uint32_t idx = FIELD(uint32_t, F, 0x38);
            uint32_t entry = Ent489490(self, idx);
            int32_t val_s = (int32_t)val;

            FIELD(uint32_t, F, 0x34) = Vt489490(R, 0);
            CALL_THIS(Vt489490(R, 6), R, entry,
                      (uint32_t)(val_s / 1000), (uint32_t)(val_s % 1000),
                      FIELD(uint32_t, F, 0x3c), 0, 0, 0);
        }
    }

    if (FIELD(uint32_t, F, 0x18) == 0xe &&
        FIELD(int32_t, self, 0x10) != 5 &&
        FIELD(int32_t, self, 0x10) != 6 &&
        FIELD(uint32_t, F, 0x3c) == 0x100) {

        uint32_t A = (GAME_VAR(uint32_t, 0xa54db4) & 0xffu) * 2u;
        uint32_t c3 = (uint32_t)GAME_VAR(uint8_t, 0xa54db3) + A;
        FIELD(uint32_t, F, 0x34) = c3;

        uint32_t clamped = c3;
        if ((int32_t)c3 >= 9) clamped = 9;
        uint32_t c2 = (uint32_t)GAME_VAR(uint8_t, 0xa54db2) + A;
        uint32_t n = clamped - ((int32_t)c3 > (int32_t)c2 ? 1u : 0u);

        uint8_t *T = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
        uint32_t X = FIELD(uint32_t, T, 0xdc);
        uint32_t Y = FIELD(uint32_t, T, 0xe4);
        FIELD(uint32_t, F, 0x18) = n;
        FIELD(uint32_t, F, 0x10) = X;
        FIELD(uint32_t, F, 0x38) = Y;

        if ((int32_t)n > 0) {
            int32_t Xv0 = (int32_t)X;
            int32_t Xr = Xv0 % 1000;
            int32_t running = Xv0 / 1000;
            FIELD(uint32_t, F, 0x3c) = n;
            FIELD(uint32_t, F, 0x14) = (uint32_t)Xr;

            uint32_t cnt = n;
            do {
                FIELD(uint32_t, F, 0x34) = 0x1b;
                Setup489490(self, F + 0x34);
                uint32_t idx = FIELD(uint32_t, F, 0x34);
                uint32_t entry = Ent489490(self, idx);
                CALL_THIS(Vt489490(R, 0x13), R, entry,
                          (uint32_t)running, FIELD(uint32_t, F, 0x14), 0, 0, 0);
                running = (int32_t)((uint32_t)running + FIELD(uint32_t, F, 0x38));
                cnt--;
                FIELD(uint32_t, F, 0x3c) = cnt;
            } while (cnt != 0);
        }

        uint32_t f18 = FIELD(uint32_t, self, 0x18);
        int32_t s = (int32_t)(f18 * 4u);
        if (s > 0x100) s = 0x100;
        FIELD(uint32_t, F, 0x34) = (uint32_t)s;
        if (FIELD(int32_t, self, 0x10) != 3) {
            s = 0x100;
            FIELD(uint32_t, F, 0x34) = 0x100;
        }

        uint32_t A2 = (GAME_VAR(uint32_t, 0xa54db4) & 0xffu) * 2u;
        FIELD(uint32_t, F, 0x3c) = A2;
        uint32_t c2b = (uint32_t)GAME_VAR(uint8_t, 0xa54db2) + A2;
        FIELD(uint32_t, F, 0x14) = c2b;
        uint32_t c3b = (uint32_t)GAME_VAR(uint8_t, 0xa54db3) + A2;

        if ((int32_t)c3b < (int32_t)c2b) {
            uint32_t notf = ~f18;
            int32_t id = (int32_t)((notf >> 4) & 1u) + 0x1c;
            uint32_t widx = ((uint32_t)(s / 2)) & 0x1ffu;
            int32_t W = FIELD(int32_t, (uint8_t *)0xa52ee8, widx * 4);

            FIELD(uint32_t, F, 0x3c) = (uint32_t)id;
            Setup489490(self, F + 0x3c);
            uint32_t idx = FIELD(uint32_t, F, 0x3c);
            uint32_t entry = Ent489490(self, idx);

            int32_t D = 0x100 - s;
            FIELD(uint32_t, F, 0x14) = (uint32_t)D;

            int32_t Xv = (int32_t)FIELD(uint32_t, F, 0x10);
            int32_t Xq = Xv / 1000;
            int32_t Xr = Xv % 1000;
            int32_t diff = (int32_t)(0x10000u - (uint32_t)W);
            int32_t Cc = Sar32_489490(diff, 12) + Xr;

            int32_t nval = (int32_t)FIELD(uint32_t, F, 0x18);
            int32_t Yval = (int32_t)FIELD(uint32_t, F, 0x38);
            int32_t arg2 = (int32_t)((uint32_t)Xq + (uint32_t)Yval * (uint32_t)nval);

            CALL_THIS(Vt489490(R, 0x12), R, entry,
                      (uint32_t)arg2, (uint32_t)Cc, (uint32_t)D, 0, 0, 0);

            uint8_t *T2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
            int32_t Z = FIELD(int32_t, T2, 0x104);
            FIELD(uint32_t, F, 0x10) = (uint32_t)Z;
            FIELD(uint32_t, F, 0x3c) = 0x20;
            Setup489490(self, F + 0x3c);

            uint32_t idx2 = FIELD(uint32_t, F, 0x3c);
            uint32_t entry2 = Ent489490(self, idx2);
            uint32_t s_final = FIELD(uint32_t, F, 0x34);
            FIELD(uint32_t, F, 0x34) = Vt489490(R, 0);

            int32_t zq = Z / 1000;
            int32_t zr = Z % 1000;
            int32_t half = D / 2;
            CALL_THIS(Vt489490(R, 0x12), R, entry2,
                      (uint32_t)((uint32_t)zq + (uint32_t)half),
                      (uint32_t)zr, s_final, 0, 0, 0);
            goto done;
        }

        if ((int32_t)c3b > (int32_t)c2b) {
            int32_t id4 = 0x1b;
            if ((int32_t)f18 < 0x100) {
                id4 = (int32_t)(((~f18) >> 4) & 1u) + 0x1e;
            }
            FIELD(uint32_t, F, 0x3c) = (uint32_t)id4;

            uint32_t vidx = ((uint32_t)(s - 0x80)) & 0x1ffu;
            int32_t V = FIELD(int32_t, (uint8_t *)0xa52ee8, vidx * 4);
            FIELD(uint32_t, F, 0x1c) = (uint32_t)V;

            Setup489490(self, F + 0x3c);
            uint32_t idx = FIELD(uint32_t, F, 0x3c);
            uint32_t entry = Ent489490(self, idx);

            int32_t Vs = Sar32_489490(V, 13);
            int32_t Xv = (int32_t)FIELD(uint32_t, F, 0x10);
            int32_t Xq = Xv / 1000;
            int32_t Xr = Xv % 1000;
            int32_t arg3 = Xr - Vs;

            int32_t nval = (int32_t)FIELD(uint32_t, F, 0x18);
            int32_t Yval = (int32_t)FIELD(uint32_t, F, 0x38);
            int32_t arg2 = (int32_t)((uint32_t)Xq + (uint32_t)Yval * (uint32_t)nval);

            FIELD(uint32_t, F, 0x1c) = Vt489490(R, 0);
            CALL_THIS(Vt489490(R, 0x12), R, entry,
                      (uint32_t)arg2, (uint32_t)arg3, (uint32_t)s, 0, 0, 0);

            uint8_t *T2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
            int32_t Z2 = FIELD(int32_t, T2, 0x10c);
            FIELD(uint32_t, F, 0x10) = (uint32_t)Z2;
            FIELD(uint32_t, F, 0x3c) = 0x21;
            uint32_t rv = Setup489490(self, F + 0x3c);

            uint32_t idx2 = FIELD(uint32_t, F, 0x3c);
            uint32_t entry2 = Ent489490(self, idx2);
            uint32_t s_final = FIELD(uint32_t, F, 0x34);
            FIELD(uint32_t, F, 0x34) = Vt489490(R, 0);

            int32_t D2 = 0x100 - (int32_t)s_final;
            int32_t half = D2 / 2;
            int32_t zq = Z2 / 1000;
            int32_t zr = Z2 % 1000;
            CALL_THIS(Vt489490(R, 0x12), R, entry2,
                      (uint32_t)((uint32_t)zq + (uint32_t)half),
                      (uint32_t)zr, rv, 0, 0, 0);
            goto done;
        }
    }

done:
    return Bump489490(self);
}
