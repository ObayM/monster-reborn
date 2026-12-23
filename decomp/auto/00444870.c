#include "../decomp.h"

static uint32_t VFunc(void *obj, uint32_t off) {
    uint8_t *vt = *(uint8_t **)obj;
    return *(uint32_t *)(vt + off);
}

static uint32_t VFuncAt(void *vt, uint32_t off) {
    return *(uint32_t *)((uint8_t *)vt + off);
}

static int32_t Sar32(int32_t x, unsigned n) {
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        return (int32_t)~((~u) >> n);
    }
    return (int32_t)(u >> n);
}

static int32_t Div2Trunc(int32_t x) {
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        u += 1u;
    }
    return Sar32((int32_t)u, 1);
}

static int32_t Div256Trunc(int32_t x) {
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        u += 255u;
    }
    return Sar32((int32_t)u, 8);
}

/* Updates and positions effect records using timing and frame parameters. */
GAME_FN(0x444870, THISCALL, void, sub_444870, (uint8_t *self, void *arg1, int32_t arg2, int32_t arg3)) {
    int32_t v14 = (int32_t)ORIG_STACK(uint32_t, 0x14);
    int32_t v1c = (int32_t)ORIG_STACK(uint32_t, 0x1c);
    int32_t width = 400;
    int32_t height = 300;
    int32_t scale = 0;

    void *obj = (void *)CALL_THIS(0x417f40, self + 0x1c, 0);
    CALL_THIS(VFunc(obj, 0x38), obj, &v1c, &v14);

    if (arg2 == 0) {
        uint32_t t = (256u - (uint32_t)arg3) * (uint32_t)v14;
        t = 0u - t;
        t <<= 1;
        scale = Sar32((int32_t)t, 8);
    } else if (arg2 > 0x80) {
        scale = (int32_t)((uint32_t)arg2 - 0x80u);
    } else if (arg2 >= 0x40) {
        width = (int32_t)(CALL_THIS(0x55c140, (void *)0x5f25e8) % 17u + 0x188u);
        height = (int32_t)(CALL_THIS(0x55c140, (void *)0x5f25e8) % 17u + 0x124u);
    }

    uint8_t *p24 = *(uint8_t **)(self + 0x24);
    int32_t val1 = *(int32_t *)(p24 + 0x4c);
    int32_t idx1 = 9;
    void *mgr = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(mgr, 0), mgr, &idx1);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)idx1, 0xffffffffu);

    uint8_t *base1 = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(base1 + (uint32_t)idx1 * 4u) = 0;

    int32_t half_scale = Div2Trunc(scale);

    int32_t y1 = -Div2Trunc(v14);
    y1 -= (val1 % 1000);
    y1 += half_scale;
    y1 += height;

    int32_t x1 = (val1 / 1000) - Div2Trunc(v1c);
    x1 += width;

    void *vt1 = *(void **)arg1;
    uint8_t *base2 = *(uint8_t **)(self + 0x7c);
    void *rec1 = *(void **)(base2 + (uint32_t)idx1 * 8u + 4u);
    CALL_THIS(VFuncAt(vt1, 0x48), arg1, rec1, x1, y1, arg3, 0, 0, 0);

    p24 = *(uint8_t **)(self + 0x24);
    int32_t val2 = *(int32_t *)(p24 + 0x54);
    int32_t idx2 = 10;
    mgr = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(mgr, 0), mgr, &idx2);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)idx2, 0xffffffffu);

    base1 = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(base1 + (uint32_t)idx2 * 4u) = 0;

    void *vt2 = *(void **)arg1;

    int32_t y2 = -Div2Trunc(v14);
    y2 -= (val2 % 1000);
    y2 += half_scale;
    y2 += height;

    int32_t x2 = (val2 / 1000) - Div2Trunc(v1c);
    x2 += width;

    base2 = *(uint8_t **)(self + 0x7c);
    void *rec2 = *(void **)(base2 + (uint32_t)idx2 * 8u + 4u);
    CALL_THIS(VFuncAt(vt2, 0x48), arg1, rec2, x2, y2, arg3, 0, 0, 0);

    int32_t idx3 = 0;
    mgr = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(mgr, 0), mgr, &idx3);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)idx3, 0xffffffffu);

    base1 = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(base1 + (uint32_t)idx3 * 4u) = 0;

    base2 = *(uint8_t **)(self + 0x7c);
    void *rec3 = *(void **)(base2 + (uint32_t)idx3 * 8u + 4u);
    void *vt3 = *(void **)arg1;
    int32_t y3 = height + half_scale;
    CALL_THIS(VFuncAt(vt3, 0x50), arg1, rec3, width, y3, 0, arg3);

    if (arg2 == 0) {
        return;
    }

    uint32_t global = GAME_VAR(uint32_t, 0x5f3254);
    uint32_t globalPlus5 = global + 5u;

    uint32_t idx4 = globalPlus5;
    mgr = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(mgr, 0), mgr, &idx4);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, idx4, 0xffffffffu);

    base1 = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(base1 + idx4 * 4u) = 0;

    base2 = *(uint8_t **)(self + 0x7c);
    void *rec4 = *(void **)(base2 + idx4 * 8u + 4u);

    int32_t out28 = (int32_t)ORIG_STACK(uint32_t, 0x28);
    int32_t out2c = (int32_t)ORIG_STACK(uint32_t, 0x2c);
    CALL_THIS(VFunc(rec4, 0x38), rec4, &out28, &out2c);

    uint32_t factor;
    if (arg2 < 0x40) {
        uint32_t ti = (((uint32_t)arg2 << 1) - 0x80u) & 0x1ffu;
        int32_t tv = *(int32_t *)(0xa52ee8u + ti * 4u);
        factor = 0x180u - (uint32_t)Sar32(tv, 9);
    } else {
        factor = 0x100u;
    }

    uint32_t idx5 = globalPlus5;
    int32_t scaled1 = Div256Trunc((int32_t)(factor * (uint32_t)out28));
    int32_t scaled2 = Div256Trunc((int32_t)(factor * (uint32_t)out2c));

    mgr = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(mgr, 0), mgr, &idx5);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, idx5, 0xffffffffu);

    base1 = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(base1 + idx5 * 4u) = 0;

    int32_t yFinal = 300 - Div2Trunc(scaled2);
    yFinal -= scale;
    int32_t xFinal = 400 - Div2Trunc(scaled1);

    base2 = *(uint8_t **)(self + 0x7c);
    void *rec5 = *(void **)(base2 + idx5 * 8u + 4u);
    void *vt4 = *(void **)arg1;
    CALL_THIS(VFuncAt(vt4, 0x48), arg1, rec5, xFinal, yFinal, arg3, 0, &scaled1, 0);
}
