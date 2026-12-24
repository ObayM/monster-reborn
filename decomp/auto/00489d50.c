#include "../decomp.h"

static void Tail_489d50(uint8_t *t, uint32_t *obj, uint8_t *F, int32_t v, int off) {
    uint8_t *b = t + 0xb0;
    uint32_t *O = (uint32_t *)FIELD(uint32_t *, t, 0x100);
    uint32_t *bvt = (uint32_t *)FIELD(uint32_t, t, 0xb0);
    uint32_t idx;
    uint32_t tbl;
    uint32_t *vt;
    uint8_t *arr;
    int32_t q;
    int32_t r;

    CALL_THIS(((uint32_t *)*O)[0], O, (uint32_t)(F + 0x1c));
    idx = FIELD(uint32_t, F, 0x1c);

    CALL_THIS(bvt[2], b, idx, 0xffffffff);

    arr = (uint8_t *)FIELD(uint32_t *, t, 0xd8);
    FIELD(uint32_t, arr, idx * 4) = 0;

    q = v / 1000;
    r = v % 1000;

    vt = (uint32_t *)*obj;
    FIELD(uint32_t, F, 0x24) = (uint32_t)vt;

    arr = (uint8_t *)FIELD(uint32_t *, t, 0x110);
    tbl = FIELD(uint32_t, arr, 4 + idx * 8);

    CALL_THIS(vt[off], obj, tbl, (uint32_t)q, (uint32_t)r, 0, 0, 0);
}

/* message handler: updates several UI entries through virtual calls */
GAME_FN(0x489d50, THISCALL, void, sub_489d50_489d50, (uint8_t *t, uint32_t *a1, int32_t a2, int32_t msg)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint8_t *b = t + 0xb0;
    uint32_t *g = GAME_VAR(uint32_t *, 0x5f33e0);
    uint32_t *obj = a1;
    int32_t msgv = msg;

    CALL_THIS(((uint32_t *)*g)[1], g, (uint32_t)(F + 0x14), (uint32_t)(F + 0x10));

    if (msgv == 0x100) {
        uint8_t *p;
        uint32_t *bvt;
        uint32_t *vt;
        uint32_t r;
        uint32_t sw;
        int32_t v;

        p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
        v = FIELD(int32_t, p, 4);
        FIELD(uint32_t, F, 0x24) = (uint32_t)v;

        vt = (uint32_t *)*obj;
        r = CALL_THIS(0x417f40, b, 0);
        CALL_THIS(vt[3], obj, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);

        sw = GAME_VAR(uint32_t, 0x5eb610);
        FIELD(uint32_t, F, 0x1c) = sw;

        if (sw == 0) {
            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 0xc);
            FIELD(uint32_t, F, 0x24) = (uint32_t)v;

            vt = (uint32_t *)*obj;
            r = CALL_THIS(0x417f40, b, 1);
            CALL_THIS(vt[3], obj, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);
        } else if (sw == 0x10 || sw == 0x18 || sw == 0x20) {
            int32_t k;
            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 0x14);
            FIELD(uint32_t, F, 0x24) = (uint32_t)v;

            vt = (uint32_t *)*obj;
            r = CALL_THIS(0x417f40, b, 2);
            CALL_THIS(vt[3], obj, r, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0, 0, 0);

            k = FIELD(int32_t, F, 0x1c) / 8;
            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 0xc + k * 8);

            FIELD(uint32_t, F, 0x24) = (uint32_t)v;
            FIELD(uint32_t, F, 0x1c) = (uint32_t)(k + 1);
            Tail_489d50(t, obj, F, v, 3);
        }

        {
            uint32_t idx = (GAME_VAR(uint8_t, 0xa54db4) == 0) + 6;
            FIELD(uint32_t, F, 0x1c) = idx;
            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 4 + (int32_t)idx * 8);
            FIELD(uint32_t, F, 0x24) = (uint32_t)v;
            Tail_489d50(t, obj, F, v, 0x13);
        }

        if (GAME_VAR(uint8_t, 0xa54dae) != 0) {
            FIELD(uint32_t, F, 0x1c) = 8;
            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 0x44);
            FIELD(uint32_t, F, 0x24) = (uint32_t)v;
            Tail_489d50(t, obj, F, v, 0x13);
        }

        if (FIELD(int32_t, F, 0x20) >= 2) {
            int32_t cnt = FIELD(int32_t, F, 0x20);
            int32_t e = cnt - 2;
            uint32_t idx;
            uint32_t *O;
            uint8_t *arr;
            uint32_t tbl;

            p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
            v = FIELD(int32_t, p, 0xc + e * 8);
            idx = (uint32_t)(e + 1);
            FIELD(uint32_t, F, 0x1c) = idx;

            O = (uint32_t *)FIELD(uint32_t *, t, 0x100);
            CALL_THIS(((uint32_t *)*O)[0], O, (uint32_t)(F + 0x1c));
            idx = FIELD(uint32_t, F, 0x1c);

            bvt = (uint32_t *)FIELD(uint32_t, t, 0xb0);
            CALL_THIS(bvt[2], b, idx, 0xffffffff);

            arr = (uint8_t *)FIELD(uint32_t *, t, 0xd8);
            FIELD(uint32_t, arr, idx * 4) = 0;

            vt = (uint32_t *)*obj;
            arr = (uint8_t *)FIELD(uint32_t *, t, 0x110);
            tbl = FIELD(uint32_t, arr, 4 + idx * 8);

            CALL_THIS(vt[0x12], obj, tbl, (uint32_t)(v / 1000), (uint32_t)(v % 1000), 0x80, 0, 0, 0);
        }
    } else {
        uint8_t *p;
        uint32_t *O;
        uint32_t *bvt;
        uint32_t *vt;
        uint32_t idx;
        uint8_t *arr;
        uint32_t tbl;
        int32_t v;

        p = (uint8_t *)FIELD(uint32_t *, t, 0xb8);
        O = (uint32_t *)FIELD(uint32_t *, t, 0x100);

        FIELD(uint32_t, F, 0x24) = 0;
        v = FIELD(int32_t, p, 4);

        CALL_THIS(((uint32_t *)*O)[0], O, (uint32_t)(F + 0x24));
        idx = FIELD(uint32_t, F, 0x24);

        bvt = (uint32_t *)FIELD(uint32_t, t, 0xb0);
        CALL_THIS(bvt[2], b, idx, 0xffffffff);

        arr = (uint8_t *)FIELD(uint32_t *, t, 0xd8);
        FIELD(uint32_t, arr, idx * 4) = 0;

        vt = (uint32_t *)*obj;
        arr = (uint8_t *)FIELD(uint32_t *, t, 0x110);
        tbl = FIELD(uint32_t, arr, 4 + idx * 8);

        CALL_THIS(vt[6], obj, tbl, (uint32_t)(v / 1000), (uint32_t)(v % 1000), (uint32_t)msgv, 0, 0, 0);
    }
}
