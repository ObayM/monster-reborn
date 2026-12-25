#include "../decomp.h"

static uint32_t Load32(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void Store32(uint32_t addr, uint32_t value) {
    *(uint32_t *)(uintptr_t)addr = value;
}

static int32_t Mul32(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* updates an effect object's coordinates and issues its rendered pieces */
GAME_FN(0x456b90, THISCALL, void, DiceEffect_Draw, (uint8_t *self, uint32_t arg)) {
    uint32_t self_addr = (uint32_t)(uintptr_t)self;
    uint32_t *F = (uint32_t *)(void *)guest_frame();
    int32_t v2;
    int32_t flag;
    int32_t sine;
    int32_t bp;
    int32_t cur;
    int32_t ebp_hold;

    (void)arg;

    v2 = (int32_t)Load32(self_addr + 0x10);
    flag = ((int32_t)Load32(self_addr + 0x1c) < 300) ? 1 : 0;
    F[0x20 / 4] = (uint32_t)flag;

    sine = 0;
    F[0x10 / 4] = 0;

    if (v2 < 0) {
        F[0x10 / 4] = 0;
        sine = 0;
    } else if (v2 < 0x100) {
        uint32_t idx = (((uint32_t)v2 & 0xffu) - 0x80u) & 0x1ffu;
        sine = ((int32_t *)(uintptr_t)0xa52ee8)[idx] >> 7;
        F[0x10 / 4] = (uint32_t)sine;
    } else if (v2 < 0x180) {
        uint32_t idx = ((((uint32_t)v2 * 2u) & 0xffu) - 0x80u) & 0x1ffu;
        sine = ((int32_t *)(uintptr_t)0xa52ee8)[idx] >> 9;
        F[0x10 / 4] = (uint32_t)sine;
    }

    bp = sine / 2 + 0x100;
    if (v2 < -0xc0) {
        bp = (int32_t)((uint32_t)Mul32(v2, 4) + 0x400u);
    }

    if (v2 > 0) {
        if (v2 <= 0x180) {
            int32_t g = GAME_VAR(int32_t, 0x5db570);
            int32_t base_y = 0x16c + (flag ? -128 : 0);
            int32_t iv7 = (0x180 - v2) / 8;
            int32_t old18 = (int32_t)Load32(self_addr + 0x18);
            int32_t old1c = (int32_t)Load32(self_addr + 0x1c);
            int32_t den = iv7 + 1;

            F[0x34 / 4] = 300;
            F[0x30 / 4] = (uint32_t)g;

            Store32(self_addr + 0x18,
                    (uint32_t)(Mul32(old18 - g, iv7) / den + g));
            Store32(self_addr + 0x1c,
                    (uint32_t)(Mul32(old1c - base_y, iv7) / den + base_y));
        } else if (v2 <= 0x1c0) {
            int32_t g = GAME_VAR(int32_t, 0x5db570);
            Store32(self_addr + 0x18, (uint32_t)g);
            if (flag != 0) {
                Store32(self_addr + 0x1c, (uint32_t)(v2 - 0x94));
            } else {
                Store32(self_addr + 0x1c, (uint32_t)(0x2ec - v2));
            }
        }
    }

    cur = (int32_t)Load32(self_addr + 0x10);

    if (cur < 0x1c0) {
        int32_t idx_this;
        int32_t aval;
        int32_t bval;
        int32_t ecx1;
        int32_t divisor1;
        int32_t rem1;
        int32_t num1;
        int32_t quot1;
        uint32_t idx1;
        uint32_t alloc_obj;
        uint32_t alloc_vt;
        uint32_t self20;
        uint32_t mgr_vt;
        uint32_t arr48;
        uint32_t tbl80;
        uint32_t obj;
        uint32_t obj_vt;
        int32_t t25;
        int32_t t7;
        int32_t lim;
        int32_t arg0_addr;
        int32_t arg2;
        int32_t arg3;
        int32_t divisor2;
        int32_t num2;
        int32_t rem2;
        int32_t quot2;
        int32_t neg50;

        F[0x48 / 4] = 2;
        F[0x4c / 4] = 2;
        F[0x50 / 4] = 2;
        F[0x58 / 4] = 8;
        F[0x60 / 4] = 8;
        F[0x40 / 4] = 4;
        F[0x44 / 4] = 4;
        F[0x54 / 4] = 4;
        F[0x5c / 4] = 4;
        F[0x64 / 4] = 0;
        F[0x68 / 4] = 4;
        F[0x6c / 4] = 0;

        idx_this = (int32_t)Load32(self_addr + 0x14);
        aval = 0;
        if (cur > 0x100) {
            if (idx_this == 0) {
                aval = (int32_t)ORIG_STACK(uint32_t, 0x3c);
            } else {
                aval = (int32_t)F[(0x3c / 4) + idx_this];
            }
        }
        F[0x14 / 4] = (uint32_t)aval;

        bval = (int32_t)F[(0x54 / 4) + idx_this];
        F[0x24 / 4] = (uint32_t)bval;

        ecx1 = aval + 1;
        divisor1 = (int32_t)Load32(Load32(self_addr + 0x28) +
                                  (uint32_t)ecx1 * 8u + 4u);
        F[0x2c / 4] = (uint32_t)divisor1;

        if (flag != 0) {
            num1 = cur / 8 + bval + 0x100;
        } else {
            num1 = bval - cur / 8 + 0xff;
        }
        rem1 = num1 % divisor1;
        F[0x18 / 4] = (uint32_t)ecx1;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx1 = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx1, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx1 * 4u, 0);

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx1 * 8u + 4u);
        obj_vt = Load32(obj);
        CALL_THIS(Load32(obj_vt + 0x38), (void *)(uintptr_t)obj,
                  (void *)(F + (0x28 / 4)), (void *)(F + (0x1c / 4)));

        F[0x44 / 4] = 0;
        quot1 = (int32_t)F[0x28 / 4] / (int32_t)F[0x2c / 4];
        F[0x4c / 4] = F[0x1c / 4];
        F[0x2c / 4] = (uint32_t)quot1;
        F[0x40 / 4] = (uint32_t)Mul32(quot1, rem1);
        F[0x48 / 4] = (uint32_t)Mul32(rem1 + 1, quot1);

        t25 = Mul32((int32_t)F[0x10 / 4], 25) / 256;
        t7 = Mul32(bp, 7) / 256;
        F[0x38 / 4] = (uint32_t)(t7 + t25);

        ebp_hold = Mul32(bp, 9) / 256 + t25;

        lim = (bp < 0x100) ? bp : 0x100;
        F[0x30 / 4] = (uint32_t)(Mul32(lim, quot1) / 256);
        F[0x34 / 4] = (uint32_t)(Mul32(lim, (int32_t)F[0x1c / 4]) / 256);

        F[0x18 / 4] = (uint32_t)(aval + 1);
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx1 = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx1, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx1 * 4u, 0);

        arg0_addr = (int32_t)F[0x74 / 4];
        F[0x2c / 4] = Load32((uint32_t)arg0_addr);

        arg3 = ebp_hold - (int32_t)F[0x34 / 4] / 2
               + (int32_t)Load32(self_addr + 0x1c);
        arg2 = (int32_t)Load32(self_addr + 0x18)
               - (int32_t)F[0x30 / 4] / 2
               + (int32_t)F[0x38 / 4];

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx1 * 8u + 4u);
        CALL_THIS(Load32((uint32_t)F[0x2c / 4] + 0x4c),
                  (void *)(uintptr_t)arg0_addr,
                  (void *)(uintptr_t)obj,
                  arg2, arg3,
                  (void *)(F + (0x40 / 4)),
                  (void *)(F + (0x30 / 4)),
                  0u);

        aval = (int32_t)F[0x14 / 4];
        divisor2 = (int32_t)Load32(Load32(self_addr + 0x28) +
                                   (uint32_t)aval * 8u + 4u);
        F[0x28 / 4] = (uint32_t)divisor2;

        if (flag != 0) {
            num2 = cur / 8 + (int32_t)F[0x24 / 4] + 0x100;
        } else {
            num2 = (int32_t)F[0x24 / 4] - cur / 8 + 0xff;
        }
        rem2 = num2 % divisor2;
        F[0x18 / 4] = (uint32_t)aval;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx1 = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx1, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx1 * 4u, 0);

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx1 * 8u + 4u);
        obj_vt = Load32(obj);
        CALL_THIS(Load32(obj_vt + 0x38), (void *)(uintptr_t)obj,
                  (void *)(F + (0x2c / 4)), (void *)(F + (0x24 / 4)));

        F[0x44 / 4] = 0;
        quot2 = (int32_t)F[0x2c / 4] / (int32_t)F[0x28 / 4];
        F[0x4c / 4] = F[0x24 / 4];

        F[0x40 / 4] = (uint32_t)Mul32(quot2, rem2);
        F[0x48 / 4] = (uint32_t)Mul32(rem2 + 1, quot2);

        neg50 = Mul32(-50, (int32_t)F[0x10 / 4]) / 256;

        F[0x30 / 4] = (uint32_t)(Mul32(quot2, bp) / 256);
        F[0x34 / 4] = (uint32_t)(Mul32((int32_t)F[0x24 / 4], bp) / 256);

        F[0x18 / 4] = (uint32_t)aval;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx1 = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx1, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx1 * 4u, 0);

        arg3 = neg50 - (int32_t)F[0x30 / 4] / 2
               + (int32_t)Load32(self_addr + 0x1c);
        arg2 = (int32_t)Load32(self_addr + 0x18)
               - (int32_t)F[0x30 / 4] / 2;

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx1 * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)arg0_addr) + 0x4c),
                  (void *)(uintptr_t)arg0_addr,
                  (void *)(uintptr_t)obj,
                  arg2, arg3,
                  (void *)(F + (0x40 / 4)),
                  (void *)(F + (0x30 / 4)),
                  0u);
    } else {
        int32_t arg0_addr;
        int32_t ebp_b;
        uint32_t alloc_obj;
        uint32_t alloc_vt;
        uint32_t self20;
        uint32_t mgr_vt;
        uint32_t arr48;
        uint32_t tbl80;
        uint32_t obj;
        uint32_t obj_vt;
        uint32_t idx;
        int32_t half24;
        int32_t x;
        int32_t y;

        F[0x14 / 4] = 0x100;
        if (cur > 0x2c0) {
            F[0x14 / 4] = (uint32_t)Mul32(0x300 - cur, 4);
        }

        ebp_b = (int32_t)Load32(self_addr + 0x14) + 6;
        F[0x18 / 4] = (uint32_t)ebp_b;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx * 4u, 0);

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx * 8u + 4u);
        obj_vt = Load32(obj);
        CALL_THIS(Load32(obj_vt + 0x38), (void *)(uintptr_t)obj,
                  (void *)(F + (0x24 / 4)), (void *)(F + (0x2c / 4)));

        F[0x18 / 4] = 6;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        idx = F[0x18 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx * 4u, 0);

        arg0_addr = (int32_t)F[0x74 / 4];
        half24 = (int32_t)F[0x24 / 4] / 2;
        x = (int32_t)Load32(self_addr + 0x18) - half24;
        y = (int32_t)Load32(self_addr + 0x1c) - half24;

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)arg0_addr) + 0x48),
                  (void *)(uintptr_t)arg0_addr,
                  (void *)(uintptr_t)obj,
                  x, y,
                  (int32_t)F[0x14 / 4],
                  0u, 0u, 0u);

        F[0x74 / 4] = (uint32_t)ebp_b;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x74 / 4)));

        idx = F[0x74 / 4];
        self20 = self_addr + 0x20;
        mgr_vt = Load32(self20);
        CALL_THIS(Load32(mgr_vt + 8), (void *)(uintptr_t)self20,
                  idx, 0xffffffffu);

        arr48 = Load32(self_addr + 0x48);
        Store32(arr48 + idx * 4u, 0);

        half24 = (int32_t)F[0x24 / 4] / 2;
        x = (int32_t)Load32(self_addr + 0x18) - half24;
        y = (int32_t)Load32(self_addr + 0x1c) - half24;

        tbl80 = Load32(self_addr + 0x80);
        obj = Load32(tbl80 + idx * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)arg0_addr) + 0x48),
                  (void *)(uintptr_t)arg0_addr,
                  (void *)(uintptr_t)obj,
                  x, y,
                  (int32_t)F[0x14 / 4],
                  0u, 0u, 0u);
    }

    cur = (int32_t)Load32(self_addr + 0x10);
    if (cur == 0x100 || cur == 0x180) {
        CALL(Sound_Play, 0x1000001c, 0);
    }
}
