#include "../decomp.h"

static uint32_t Sar8_47e490(uint32_t v) {
    if (v & 0x80000000u)
        return (v >> 8) | 0xff000000u;
    return v >> 8;
}

static uint32_t HalfTrunc_47e490(int32_t x) {
    uint32_t u = (uint32_t)x;
    if (x < 0)
        u += 1u;
    if (u & 0x80000000u)
        return (u >> 1) | 0x80000000u;
    return u >> 1;
}

/* selects a size, reserves two slots and invokes the positioned draw/update methods */
GAME_FN(0x47e490, THISCALL, uint32_t, sub_47e490, (void *self, void *arg1, int32_t arg2)) {
    uint8_t *g = (uint8_t *)guest_frame();
    volatile uint32_t *w = (volatile uint32_t *)g;

    int32_t arg2v = (int32_t)w[15];
    int32_t rem10 = arg2v % 10;
    int32_t quot10 = arg2v / 10;

    uint32_t selected = 0x100u;
    uint32_t t = (GAME_VAR(uint32_t, 0x5f2fb4) * 4u) & 0xffu;
    if (t < 0x40u) {
        uint32_t i = (t + t - 0x80u) & 0x1ffu;
        int32_t v = GAME_VAR(int32_t, 0xa52ee8u + i * 4u);
        selected = Sar8_47e490((uint32_t)v);
    } else if (t > 0xc0u) {
        uint32_t i = (t + t + 0x80u) & 0x1ffu;
        int32_t v = GAME_VAR(int32_t, 0xa52ee8u + i * 4u);
        selected = Sar8_47e490((uint32_t)v);
    }

    w[5] = selected;
    w[7] = GAME_VAR(uint32_t, 0x5f3004);
    w[8] = GAME_VAR(uint32_t, 0x5f3008);
    w[4] = 0x0au;

    void *obj1 = FIELD(void *, self, 0x3cc);
    uint32_t *vt = *(uint32_t **)obj1;
    CALL_THIS(vt[0], obj1, (void *)(g + 0x10));

    uint32_t idx1 = w[4];
    void *obj2 = (uint8_t *)self + 0x37c;
    uint32_t *vt2 = *(uint32_t **)obj2;
    CALL_THIS(vt2[2], obj2, idx1, 0xffffffffu);

    uint32_t *arr = FIELD(uint32_t *, self, 0x3a4);
    uint32_t idx2 = w[4];
    arr[idx2] = 0u;

    uint32_t *recs = FIELD(uint32_t *, self, 0x3dc);
    uint32_t idx3 = w[4];
    void *recobj = *(void **)((uint8_t *)recs + idx3 * 8u + 4u);
    uint32_t *recvt = *(uint32_t **)recobj;
    CALL_THIS(recvt[14], recobj, (void *)(g + 0x18), (void *)(g + 0x3c));

    void *p384 = FIELD(void *, self, 0x384);
    int32_t divisor = FIELD(int32_t, p384, 0x54);
    int32_t q = (int32_t)w[15] / divisor;

    w[9] = 0u;
    w[15] = (uint32_t)q;
    uint32_t remDiv = (GAME_VAR(uint32_t, 0x5f2fb4) >> 2) % (uint32_t)divisor;
    w[10] = remDiv * (uint32_t)q;

    uint32_t sel_before = w[5];
    uint32_t rect_right = w[6];
    w[11] = rect_right;
    w[12] = (remDiv + 1u) * (uint32_t)q;

    if (sel_before == 0x100u) {
        w[4] = 0x0au;
        obj1 = FIELD(void *, self, 0x3cc);
        vt = *(uint32_t **)obj1;
        CALL_THIS(vt[0], obj1, (void *)(g + 0x10));

        uint32_t b_idx1 = w[4];
        obj2 = (uint8_t *)self + 0x37c;
        vt2 = *(uint32_t **)obj2;
        CALL_THIS(vt2[2], obj2, b_idx1, 0xffffffffu);

        arr = FIELD(uint32_t *, self, 0x3a4);
        uint32_t b_idx2 = w[4];
        void *arg1p = (void *)(uint32_t)w[14];
        arr[b_idx2] = 0u;

        uint32_t arg1_vt = FIELD(uint32_t, arg1p, 0);
        uint32_t g2bits = w[8];
        w[5] = arg1_vt;

        uint32_t qbits = w[15];
        uint32_t g1bits = w[7];
        uint32_t widthbits = w[6];

        uint32_t y = (uint32_t)FIELD(int32_t, self, 0x420)
                   + HalfTrunc_47e490((int32_t)g2bits)
                   + (uint32_t)quot10 * 87u
                   - HalfTrunc_47e490((int32_t)qbits);

        uint32_t x = (uint32_t)FIELD(int32_t, self, 0x41c)
                   + HalfTrunc_47e490((int32_t)g1bits)
                   - HalfTrunc_47e490((int32_t)widthbits)
                   + (uint32_t)rem10 * 55u;

        uint32_t b_idx3 = w[4];
        recs = FIELD(uint32_t *, self, 0x3dc);
        void *rec = *(void **)((uint8_t *)recs + b_idx3 * 8u + 4u);
        void *arg1_call = (void *)(uint32_t)w[14];
        uint32_t *vt_final = (uint32_t *)(uint32_t)w[5];
        return CALL_THIS(vt_final[2], arg1_call, rec, x, y, (void *)(g + 0x24), 0u, 0u);
    } else {
        w[4] = 0x0au;
        obj1 = FIELD(void *, self, 0x3cc);
        vt = *(uint32_t **)obj1;
        CALL_THIS(vt[0], obj1, (void *)(g + 0x10));

        uint32_t b_idx1 = w[4];
        obj2 = (uint8_t *)self + 0x37c;
        vt2 = *(uint32_t **)obj2;
        CALL_THIS(vt2[2], obj2, b_idx1, 0xffffffffu);

        arr = FIELD(uint32_t *, self, 0x3a4);
        uint32_t b_idx2 = w[4];
        void *arg1p = (void *)(uint32_t)w[14];
        arr[b_idx2] = 0u;

        uint32_t sel_now = w[5];
        uint32_t g2bits = w[8];
        uint32_t arg1_vt = FIELD(uint32_t, arg1p, 0);
        w[5] = arg1_vt;

        uint32_t qbits = w[15];
        uint32_t g1bits = w[7];
        uint32_t widthbits = w[6];

        uint32_t y = (uint32_t)FIELD(int32_t, self, 0x420)
                   + HalfTrunc_47e490((int32_t)g2bits)
                   + (uint32_t)quot10 * 87u
                   - HalfTrunc_47e490((int32_t)qbits);

        uint32_t x = (uint32_t)FIELD(int32_t, self, 0x41c)
                   + HalfTrunc_47e490((int32_t)g1bits)
                   - HalfTrunc_47e490((int32_t)widthbits)
                   + (uint32_t)rem10 * 55u;

        uint32_t b_idx3 = w[4];
        recs = FIELD(uint32_t *, self, 0x3dc);
        void *rec = *(void **)((uint8_t *)recs + b_idx3 * 8u + 4u);
        void *arg1_call = (void *)(uint32_t)w[14];
        uint32_t *vt_final = (uint32_t *)(uint32_t)w[5];
        return CALL_THIS(vt_final[4], arg1_call, rec, x, y, sel_now, (void *)(g + 0x24), 0u, 0u);
    }
}
