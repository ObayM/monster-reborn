#include "../decomp.h"

/* updates UI time fields and entries through several virtual calls */
static void Tail_489d50(uint8_t *t, uint32_t *obj, uint8_t *F, int32_t v, int off) {
    uint8_t *arr;
    uint8_t *arr2;
    uint32_t idx;
    uint32_t tbl;
    int32_t q;
    int32_t r;
    uint32_t *O;
    uint32_t *Ovt;
    uint32_t *bobj;
    uint32_t *bvt;
    uint32_t *vt;

    O = FIELD(uint32_t *, t, 0x100);
    Ovt = (uint32_t *)*O;
    CALL_THIS(Ovt[0], O, (uint32_t)(F + 0x1c));

    idx = FIELD(uint32_t, F, 0x1c);

    bobj = (uint32_t *)(t + 0xb0);
    bvt = (uint32_t *)*bobj;
    CALL_THIS(bvt[2], bobj, idx, 0xffffffff);

    arr = (uint8_t *)FIELD(uint32_t *, t, 0xd8);
    FIELD(uint32_t, arr, idx * 4) = 0;

    q = v / 1000;
    r = v % 1000;

    vt = (uint32_t *)*obj;
    FIELD(uint32_t, F, 0x24) = (uint32_t)vt;

    arr2 = (uint8_t *)FIELD(uint32_t *, t, 0x110);
    tbl = FIELD(uint32_t, arr2, 4 + idx * 8);

    CALL_THIS(vt[off], obj, tbl, (uint32_t)q, (uint32_t)r, 0, 0, 0);
}

GAME_FN(0x489d50, THISCALL, void, sub_489d50_489d50, (uint8_t *self, uint32_t *a1, int32_t a2, int32_t a3)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t *g;
    uint32_t *gvt;
    int32_t msg;

    g = GAME_VAR(uint32_t *, 0x5f33e0);
    gvt = (uint32_t *)*g;
    CALL_THIS(gvt[1], g, (uint32_t)(F + 0x14), (uint32_t)(F + 0x10));

    msg = FIELD(int32_t, F, 0x24);

    if (msg == 0x100) {
        uint8_t *p;
        uint32_t *obj;
        uint32_t *bobj;
        uint32_t *vt;
        uint32_t helper_ret;
        uint32_t sw;
        int32_t v;
        int32_t q;
        int32_t r;

        bobj = (uint32_t *)(self + 0xb0);

        p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
        v = FIELD(int32_t, p, 4);
        FIELD(int32_t, F, 0x24) = v;

        obj = (uint32_t *)FIELD(uint32_t *, F, 0x1c);
        vt = (uint32_t *)*obj;

        q = v / 1000;
        r = v % 1000;
        helper_ret = CALL_THIS(0x417f40, bobj, 0);
        CALL_THIS(vt[3], obj, helper_ret, (uint32_t)q, (uint32_t)r, 0, 0, 0);

        sw = GAME_VAR(uint32_t, 0x5eb610);
        FIELD(uint32_t, F, 0x1c) = sw;

        if (sw == 0) {
            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v = FIELD(int32_t, p, 0xc);
            FIELD(int32_t, F, 0x24) = v;

            vt = (uint32_t *)*obj;
            q = v / 1000;
            r = v % 1000;
            helper_ret = CALL_THIS(0x417f40, bobj, 1);
            CALL_THIS(vt[3], obj, helper_ret, (uint32_t)q, (uint32_t)r, 0, 0, 0);
        } else if (sw == 0x10 || sw == 0x18 || sw == 0x20) {
            int32_t k;
            int32_t v2;
            int32_t swread;

            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v = FIELD(int32_t, p, 0x14);
            FIELD(int32_t, F, 0x24) = v;

            vt = (uint32_t *)*obj;
            q = v / 1000;
            r = v % 1000;
            helper_ret = CALL_THIS(0x417f40, bobj, 2);
            CALL_THIS(vt[3], obj, helper_ret, (uint32_t)q, (uint32_t)r, 0, 0, 0);

            swread = FIELD(int32_t, F, 0x1c);
            k = swread / 8;
            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v2 = FIELD(int32_t, p, 0xc + k * 8);

            FIELD(int32_t, F, 0x24) = v2;
            FIELD(uint32_t, F, 0x1c) = (uint32_t)(k + 1);

            Tail_489d50(self, obj, F, v2, 3);
        }

        {
            uint32_t idx67;
            int32_t v3;

            idx67 = (uint32_t)(GAME_VAR(uint8_t, 0xa54db4) == 0) + 6;
            FIELD(uint32_t, F, 0x1c) = idx67;

            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v3 = FIELD(int32_t, p, 4 + (int32_t)idx67 * 8);
            FIELD(int32_t, F, 0x24) = v3;

            Tail_489d50(self, obj, F, v3, 0x13);
        }

        if (GAME_VAR(uint8_t, 0xa54dae) != 0) {
            int32_t v4;

            FIELD(uint32_t, F, 0x1c) = 8;
            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v4 = FIELD(int32_t, p, 0x44);
            FIELD(int32_t, F, 0x24) = v4;

            Tail_489d50(self, obj, F, v4, 0x13);
        }

        if (FIELD(int32_t, F, 0x20) >= 2) {
            int32_t count;
            int32_t e;
            int32_t v5;
            int32_t q5;
            int32_t r5;
            uint32_t idx5;
            uint32_t *O;
            uint32_t *Ovt;
            uint32_t *bvt;
            uint32_t *vt5;
            uint8_t *arr;
            uint8_t *arr2;
            uint32_t tbl5;

            count = FIELD(int32_t, F, 0x20);
            e = count - 2;
            p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
            v5 = FIELD(int32_t, p, 0xc + e * 8);

            FIELD(uint32_t, F, 0x1c) = (uint32_t)(e + 1);

            q5 = v5 / 1000;
            r5 = v5 % 1000;

            O = FIELD(uint32_t *, self, 0x100);
            Ovt = (uint32_t *)*O;
            CALL_THIS(Ovt[0], O, (uint32_t)(F + 0x1c));

            idx5 = FIELD(uint32_t, F, 0x1c);

            bvt = (uint32_t *)*bobj;
            CALL_THIS(bvt[2], bobj, idx5, 0xffffffff);

            arr = (uint8_t *)FIELD(uint32_t *, self, 0xd8);
            FIELD(uint32_t, arr, idx5 * 4) = 0;

            arr2 = (uint8_t *)FIELD(uint32_t *, self, 0x110);
            vt5 = (uint32_t *)*obj;
            tbl5 = FIELD(uint32_t, arr2, 4 + idx5 * 8);

            CALL_THIS(vt5[0x12], obj, tbl5, (uint32_t)q5, (uint32_t)r5, 0x80, 0, 0, 0);
        }
    } else {
        uint8_t *p;
        uint8_t *arr;
        uint8_t *arr2;
        uint32_t idx;
        uint32_t tbl;
        uint32_t *O;
        uint32_t *Ovt;
        uint32_t *bobj;
        uint32_t *bvt;
        uint32_t *obj;
        uint32_t *vt;
        int32_t v;
        int32_t q;
        int32_t r;

        p = (uint8_t *)FIELD(uint32_t *, self, 0xb8);
        O = FIELD(uint32_t *, self, 0x100);
        bobj = (uint32_t *)(self + 0xb0);

        FIELD(uint32_t, F, 0x24) = 0;
        v = FIELD(int32_t, p, 4);

        Ovt = (uint32_t *)*O;
        CALL_THIS(Ovt[0], O, (uint32_t)(F + 0x24));

        idx = FIELD(uint32_t, F, 0x24);

        bvt = (uint32_t *)*bobj;
        CALL_THIS(bvt[2], bobj, idx, 0xffffffff);

        arr = (uint8_t *)FIELD(uint32_t *, self, 0xd8);
        FIELD(uint32_t, arr, idx * 4) = 0;

        obj = (uint32_t *)FIELD(uint32_t *, F, 0x1c);
        vt = (uint32_t *)*obj;

        q = v / 1000;
        r = v % 1000;

        arr2 = (uint8_t *)FIELD(uint32_t *, self, 0x110);
        tbl = FIELD(uint32_t, arr2, 4 + idx * 8);

        CALL_THIS(vt[6], obj, tbl, (uint32_t)q, (uint32_t)r, (uint32_t)msg, 0, 0, 0);
    }
}
