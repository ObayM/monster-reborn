#include "../decomp.h"

static uint32_t HalfTrunc_420590(uint32_t x) {
    uint32_t u = x + (x >> 31);
    return (u >> 1) | (u & 0x80000000u);
}

static int32_t Sar4_420590(int32_t x) {
    uint32_t u = (uint32_t)x;
    return (int32_t)((u >> 4) | ((u & 0x80000000u) ? 0xf0000000u : 0u));
}

/* updates the timer display value for the selected mode/index */
GAME_FN(0x420590, THISCALL, void, sub_420590_420590, (uint8_t *self, uint32_t param)) {
    uint8_t *frame = (uint8_t *)guest_frame();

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
        CALL_THIS(fn, (void *)(uint32_t)obj,
                  (void *)(frame + 0x0c), (void *)(frame + 0x18));

        uint32_t d = FIELD(uint32_t, self, 0x18);
        uint32_t t = FIELD(uint32_t, d, 0x34);
        int32_t st = (int32_t)t;
        int32_t q = st / 1000;
        int32_t r = st % 1000;

        uint32_t varg = FIELD(uint32_t, frame, 0x18);
        uint32_t vloc = FIELD(uint32_t, frame, 0x0c);
        uint32_t argB = (uint32_t)r + HalfTrunc_420590(varg);
        uint32_t argA = (uint32_t)q + HalfTrunc_420590(vloc);
        uint32_t edx = (vloc & 0x80000000u) ? 0xffffffffu : 0u;

        CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), edx, argA, argB);
        return;
    }

    if (param == 2 || param == 3) {
        uint32_t origidx = 9u + (param != 2u ? 1u : 0u);
        FIELD(uint32_t, frame, 0x18) = origidx;

        uint32_t obj60 = FIELD(uint32_t, self, 0x60);
        uint32_t vt60 = FIELD(uint32_t, (void *)(uint32_t)obj60, 0);
        uint32_t fn0 = FIELD(uint32_t, (void *)(uint32_t)vt60, 0);
        CALL_THIS(fn0, (void *)(uint32_t)obj60, (void *)(frame + 0x18));

        uint32_t i_call = FIELD(uint32_t, frame, 0x18);
        uint32_t vt10 = FIELD(uint32_t, self, 0x10);
        uint32_t fn10 = FIELD(uint32_t, (void *)(uint32_t)vt10, 8);
        CALL_THIS(fn10, self + 0x10, i_call, 0xffffffffu);

        uint32_t arr38 = FIELD(uint32_t, self, 0x38);
        uint32_t i_arr = FIELD(uint32_t, frame, 0x18);
        FIELD(uint32_t, (void *)(uint32_t)arr38, i_arr * 4u) = 0;

        uint32_t arr70 = FIELD(uint32_t, self, 0x70);
        uint32_t i_obj = FIELD(uint32_t, frame, 0x18);
        uint32_t obj2 = FIELD(uint32_t, (void *)(uint32_t)arr70, i_obj * 8u + 4u);
        uint32_t vt2 = FIELD(uint32_t, (void *)(uint32_t)obj2, 0);
        uint32_t fn2 = FIELD(uint32_t, (void *)(uint32_t)vt2, 0x38);
        CALL_THIS(fn2, (void *)(uint32_t)obj2,
                  (void *)(frame + 0x10), (void *)(frame + 0x0c));

        uint32_t d = FIELD(uint32_t, self, 0x18);
        uint32_t field = FIELD(uint32_t, d, origidx * 8u + 4u);
        uint32_t dc = FIELD(uint32_t, d, 0x0c);
        int32_t sfield = (int32_t)field;
        int32_t r = sfield % 1000;
        int32_t q = (int32_t)(dc + field) / 1000;

        uint32_t cc = FIELD(uint32_t, self, 0xcc);
        uint32_t v0c = FIELD(uint32_t, frame, 0x0c);
        uint32_t v10 = FIELD(uint32_t, frame, 0x10);
        uint32_t argB = (uint32_t)r + cc + HalfTrunc_420590(v0c);
        uint32_t argA = (uint32_t)q + HalfTrunc_420590(v10);
        uint32_t edx = (v10 & 0x80000000u) ? 0xffffffffu : 0u;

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

    FIELD(uint32_t, frame, 0x18) = 0x0e;

    uint32_t obj60 = FIELD(uint32_t, self, 0x60);
    uint32_t vt60 = FIELD(uint32_t, (void *)(uint32_t)obj60, 0);
    uint32_t fn0 = FIELD(uint32_t, (void *)(uint32_t)vt60, 0);
    CALL_THIS(fn0, (void *)(uint32_t)obj60, (void *)(frame + 0x18));

    uint32_t i_call = FIELD(uint32_t, frame, 0x18);
    uint32_t vt10 = FIELD(uint32_t, self, 0x10);
    uint32_t fn10 = FIELD(uint32_t, (void *)(uint32_t)vt10, 8);
    CALL_THIS(fn10, self + 0x10, i_call, 0xffffffffu);

    uint32_t arr38 = FIELD(uint32_t, self, 0x38);
    uint32_t i_arr = FIELD(uint32_t, frame, 0x18);
    FIELD(uint32_t, (void *)(uint32_t)arr38, i_arr * 4u) = 0;

    uint32_t arr70 = FIELD(uint32_t, self, 0x70);
    uint32_t i_obj = FIELD(uint32_t, frame, 0x18);
    uint32_t obj2 = FIELD(uint32_t, (void *)(uint32_t)arr70, i_obj * 8u + 4u);
    uint32_t vt2 = FIELD(uint32_t, (void *)(uint32_t)obj2, 0);
    uint32_t fn2 = FIELD(uint32_t, (void *)(uint32_t)vt2, 0x38);
    CALL_THIS(fn2, (void *)(uint32_t)obj2,
              (void *)(frame + 0x0c), (void *)(frame + 0x10));

    uint32_t d = FIELD(uint32_t, self, 0x18);
    uint32_t field = FIELD(uint32_t, d, 0x74);
    uint32_t dc = FIELD(uint32_t, d, 0x0c);
    int32_t sfield = (int32_t)field;
    int32_t r = sfield % 1000;
    int32_t q = (int32_t)(dc + field) / 1000;

    uint32_t cc = FIELD(uint32_t, self, 0xcc);
    uint32_t v10 = FIELD(uint32_t, frame, 0x10);
    uint32_t v0c = FIELD(uint32_t, frame, 0x0c);
    uint32_t argB = (uint32_t)r + cc + HalfTrunc_420590(v10);
    uint32_t argA = (uint32_t)q + HalfTrunc_420590(v0c);
    uint32_t edx = (v0c & 0x80000000u) ? 0xffffffffu : 0u;

    CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), edx, argA, argB);
}
