#include "../decomp.h"

static int32_t HalfTrunc_420590(int32_t x) {
    uint32_t u = (uint32_t)x + ((uint32_t)x >> 31);
    return (int32_t)((u >> 1) | (u & 0x80000000u));
}

static int32_t Sar4_420590(int32_t x) {
    uint32_t u = (uint32_t)x;
    return (int32_t)((u >> 4) | ((u & 0x80000000u) ? 0xf0000000u : 0u));
}

/* updates the timer display value for the selected mode/index */
GAME_FN(0x420590, THISCALL, void, sub_420590_420590, (uint8_t *self, uint32_t param)) {
    if (param == 0) {
        uint32_t d = FIELD(uint32_t, self, 0x18);
        uint32_t sum = FIELD(uint32_t, d, 0x2c) + FIELD(uint32_t, d, 0x24);
        int32_t s = (int32_t)sum;
        int32_t q = s / 1000;
        int32_t r = s % 1000;
        CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), (uint32_t)q,
                  (uint32_t)q, (uint32_t)r);
        return;
    }

    if (param == 1) {
        uint32_t obj = CALL_THIS(0x417f40, self + 0x10, 6);
        uint32_t vt = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
        uint32_t fn = FIELD(uint32_t, (void *)(uint32_t)vt, 0x38);
        uint32_t out0c = ORIG_STACK(uint32_t, 0x0c);
        uint32_t p = param;
        CALL_THIS(fn, (void *)(uint32_t)obj, &out0c, &p);

        uint32_t d = FIELD(uint32_t, self, 0x18);
        uint32_t t = FIELD(uint32_t, d, 0x34);
        int32_t ts = (int32_t)t;
        int32_t q = ts / 1000;
        int32_t r = ts % 1000;

        uint32_t argB = (uint32_t)r + (uint32_t)HalfTrunc_420590((int32_t)p);
        uint32_t argA = (uint32_t)q + (uint32_t)HalfTrunc_420590((int32_t)out0c);
        uint32_t edx = (out0c & 0x80000000u) ? 0xffffffffu : 0u;

        CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), edx, argA, argB);
        return;
    }

    if (param == 2 || param == 3) {
        uint32_t idx = 9u + (param != 2u ? 1u : 0u);

        uint32_t obj60 = FIELD(uint32_t, self, 0x60);
        uint32_t vt60 = FIELD(uint32_t, (void *)(uint32_t)obj60, 0);
        uint32_t fn0 = FIELD(uint32_t, (void *)(uint32_t)vt60, 0);
        uint32_t val = idx;
        CALL_THIS(fn0, (void *)(uint32_t)obj60, &val);

        uint32_t vt10 = FIELD(uint32_t, self, 0x10);
        uint32_t fn10 = FIELD(uint32_t, (void *)(uint32_t)vt10, 8);
        CALL_THIS(fn10, self + 0x10, val, 0xffffffffu);

        uint32_t arr38 = FIELD(uint32_t, self, 0x38);
        FIELD(uint32_t, (void *)(uint32_t)arr38, val * 4u) = 0;

        uint32_t arr70 = FIELD(uint32_t, self, 0x70);
        uint32_t obj2 = FIELD(uint32_t, (void *)(uint32_t)arr70, val * 8u + 4u);
        uint32_t vt2 = FIELD(uint32_t, (void *)(uint32_t)obj2, 0);
        uint32_t fn2 = FIELD(uint32_t, (void *)(uint32_t)vt2, 0x38);
        uint32_t out0c = ORIG_STACK(uint32_t, 0x0c);
        uint32_t out10 = ORIG_STACK(uint32_t, 0x10);
        CALL_THIS(fn2, (void *)(uint32_t)obj2, &out10, &out0c);

        uint32_t d = FIELD(uint32_t, self, 0x18);
        uint32_t field = FIELD(uint32_t, d, idx * 8u + 4u);
        uint32_t dc = FIELD(uint32_t, d, 0x0c);
        uint32_t sum = dc + field;
        int32_t ss = (int32_t)sum;
        int32_t q = ss / 1000;
        int32_t r = ss % 1000;

        uint32_t cc = FIELD(uint32_t, self, 0xcc);
        uint32_t argB = (uint32_t)r + cc + (uint32_t)HalfTrunc_420590((int32_t)out0c);
        uint32_t argA = (uint32_t)q + (uint32_t)HalfTrunc_420590((int32_t)out10);
        uint32_t edx = (out10 & 0x80000000u) ? 0xffffffffu : 0u;

        CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), edx, argA, argB);
        return;
    }

    if ((int32_t)param < 4) {
        return;
    }

    uint32_t bfc = FIELD(uint32_t, self, 0xbfc);
    uint32_t count;
    if (bfc == 0) {
        count = 0;
    } else {
        uint32_t c00 = FIELD(uint32_t, self, 0xc00);
        count = (uint32_t)Sar4_420590((int32_t)(c00 - bfc));
    }
    if (param >= count + 4u) {
        return;
    }

    uint32_t obj60 = FIELD(uint32_t, self, 0x60);
    uint32_t vt60 = FIELD(uint32_t, (void *)(uint32_t)obj60, 0);
    uint32_t fn0 = FIELD(uint32_t, (void *)(uint32_t)vt60, 0);
    uint32_t val = 0x0e;
    CALL_THIS(fn0, (void *)(uint32_t)obj60, &val);

    uint32_t vt10 = FIELD(uint32_t, self, 0x10);
    uint32_t fn10 = FIELD(uint32_t, (void *)(uint32_t)vt10, 8);
    CALL_THIS(fn10, self + 0x10, val, 0xffffffffu);

    uint32_t arr38 = FIELD(uint32_t, self, 0x38);
    FIELD(uint32_t, (void *)(uint32_t)arr38, val * 4u) = 0;

    uint32_t arr70 = FIELD(uint32_t, self, 0x70);
    uint32_t obj2 = FIELD(uint32_t, (void *)(uint32_t)arr70, val * 8u + 4u);
    uint32_t vt2 = FIELD(uint32_t, (void *)(uint32_t)obj2, 0);
    uint32_t fn2 = FIELD(uint32_t, (void *)(uint32_t)vt2, 0x38);
    uint32_t out0c = ORIG_STACK(uint32_t, 0x0c);
    uint32_t out10 = ORIG_STACK(uint32_t, 0x10);
    CALL_THIS(fn2, (void *)(uint32_t)obj2, &out0c, &out10);

    uint32_t d = FIELD(uint32_t, self, 0x18);
    uint32_t field = FIELD(uint32_t, d, 0x74);
    uint32_t dc = FIELD(uint32_t, d, 0x0c);
    uint32_t sum = dc + field;
    int32_t ss = (int32_t)sum;
    int32_t q = ss / 1000;
    int32_t r = ss % 1000;

    uint32_t cc = FIELD(uint32_t, self, 0xcc);
    uint32_t argB = (uint32_t)r + cc + (uint32_t)HalfTrunc_420590((int32_t)out10);
    uint32_t argA = (uint32_t)q + (uint32_t)HalfTrunc_420590((int32_t)out0c);
    uint32_t edx = (out0c & 0x80000000u) ? 0xffffffffu : 0u;

    CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), edx, argA, argB);
}
