#include "../decomp.h"

static int32_t sar32(int32_t v, int n) {
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)((u >> n) | (0xffffffffu << (32 - n)));
    }
    return (int32_t)(u >> n);
}

GAME_FN(0x43c980, THISCALL, void, sub_43c980, (uint8_t *self, uint32_t arg)) {
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t *s10 = (uint32_t *)(F + 0x10);
    uint32_t *s14 = (uint32_t *)(F + 0x14);
    uint32_t *s18 = (uint32_t *)(F + 0x18);
    uint32_t *s1c = (uint32_t *)(F + 0x1c);
    uint32_t *s20 = (uint32_t *)(F + 0x20);
    uint32_t *s24 = (uint32_t *)(F + 0x24);
    uint32_t *s28 = (uint32_t *)(F + 0x28);
    uint32_t *s2c = (uint32_t *)(F + 0x2c);
    uint32_t *s30 = (uint32_t *)(F + 0x30);
    uint32_t *s34 = (uint32_t *)(F + 0x34);
    uint32_t *s38 = (uint32_t *)(F + 0x38);
    uint32_t *s3c = (uint32_t *)(F + 0x3c);
    uint32_t *s40 = (uint32_t *)(F + 0x40);
    uint32_t *s44 = (uint32_t *)(F + 0x44);
    uint32_t *s48 = (uint32_t *)(F + 0x48);
    uint32_t *s4c = (uint32_t *)(F + 0x4c);
    uint32_t *s54 = (uint32_t *)(F + 0x54);

    uint32_t w0 = *(uint16_t *)(self + 0x24);
    uint32_t seed = (((uint8_t)w0 & 0x3e) == 0x1c) ? 2u : 0u;
    uint32_t a1 = w0 & 1u;
    uint32_t a2 = (w0 >> 1) & 0x1fu;

    *s18 = seed;
    uint64_t q = CALL_CDECL64(0x45c280, a1, a2, 0);
    uint32_t qlo = (uint32_t)q;
    uint32_t qhi = (uint32_t)(q >> 32);

    *s20 = qlo;
    int32_t width0 = GAME_VAR(int32_t, 0x5f3004);
    int32_t wh0 = width0 / 2;
    uint32_t adjx = qlo - (uint32_t)wh0;
    *s20 = adjx;

    int32_t height0 = GAME_VAR(int32_t, 0x5f3008);
    int32_t hh0 = height0 / 2;
    uint32_t adjy = qhi - (uint32_t)hh0;
    *s24 = adjy;

    uint8_t *mgr = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
    uint32_t r417 = CALL_THIS(0x417f40, mgr, 1);
    uint8_t *p417 = (uint8_t *)(uintptr_t)(r417 + 0x18u);

    *s10 = seed;
    *s40 = *(uint32_t *)(p417 + 0);
    *s44 = *(uint32_t *)(p417 + 4);
    *s48 = *(uint32_t *)(p417 + 8);
    *s4c = *(uint32_t *)(p417 + 12);

    {
        uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(mgr + 0x50);
        uint32_t avt = *(uint32_t *)alloc;
        uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
        CALL_THIS(afn, alloc, s10);
    }

    {
        uint32_t idx = *s10;
        uint32_t mvt = *(uint32_t *)mgr;
        CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), mgr, idx, 0xffffffffu);
        uint32_t arr = *(uint32_t *)(mgr + 0x28);
        *(uint32_t *)((uint8_t *)(uintptr_t)arr + idx * 4u) = 0;
    }

    uint8_t *p2;
    {
        uint32_t idx = *s10;
        uint32_t tbl = *(uint32_t *)(mgr + 0x60);
        uint32_t ent = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + idx * 8u + 4u);
        p2 = (uint8_t *)(uintptr_t)(ent + 0x18u);
    }
    *s30 = *(uint32_t *)(p2 + 0);
    *s34 = *(uint32_t *)(p2 + 4);
    *s38 = *(uint32_t *)(p2 + 8);

    uint32_t type = *(uint32_t *)(self + 0x18);
    int32_t edi_val = *(int32_t *)(self + 0xb8);
    *s3c = *(uint32_t *)(p2 + 12);
    *s10 = (uint32_t)edi_val;

    if (type == 6) {
        uint16_t *wp = (uint16_t *)(self + 0x24);
        *wp = (uint16_t)(*wp & 0x7fffu);
        CALL_THIS(0x4189d0, self, wp);
        CALL_THIS(0x418a80, self);
        int32_t angle = *(int32_t *)(self + 0x1c);
        int32_t ev;
        if (angle < 0x40) {
            ev = 0x40 - angle;
        } else {
            if (angle < 0x100) {
                return;
            }
            ev = angle - 0x100;
        }
        uint32_t prod = (uint32_t)ev * (uint32_t)edi_val;
        int32_t comp = (int32_t)prod / 64;
        *s10 = (uint32_t)comp;
        edi_val = comp;
    }

    if (edi_val == 0) {
        return;
    }

    int32_t step;
    if (edi_val < 0x28) {
        step = (edi_val - 1) / 4;
    } else {
        step = 10;
    }
    int32_t d = 10 - step;

    uint8_t *argp = (uint8_t *)0;

    if ((int32_t)*s20 > 0x190) {
        *s38 = (uint32_t)((int32_t)*s38 / 2);
        *s48 = *s48 - (uint32_t)d;
        *s3c = *s3c - (uint32_t)d;
        uint32_t v4c = *s4c - (uint32_t)d;
        *s4c = v4c;
        *s14 = 1;
        *s44 = v4c - ((uint32_t)step * 2u);
        *s30 = *s30 + (uint32_t)d;

        uint8_t *m2 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m2 + 0x50);
            uint32_t avt = *(uint32_t *)alloc;
            uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
            CALL_THIS(afn, alloc, s14);
        }

        uint32_t ix1 = *s14;
        {
            uint32_t mvt = *(uint32_t *)m2;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m2, ix1, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(m2 + 0x28);
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix1 * 4u) = 0;
        }

        argp = (uint8_t *)(uintptr_t)*s54;

        uint32_t tbl = *(uint32_t *)(m2 + 0x60);
        uint32_t obj1 = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + ix1 * 8u + 4u);
        uint32_t avt = *(uint32_t *)argp;
        uint32_t fn10 = *(uint32_t *)((uint8_t *)(uintptr_t)avt + 0x10);
        uint32_t sum = *s44 + *s24;
        CALL_THIS(fn10, argp, obj1, *s20, sum, 0x80u, s40, 0, 0);

        *s54 = *s18;
        m2 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m2 + 0x50);
            uint32_t avt2 = *(uint32_t *)alloc;
            uint32_t afn2 = *(uint32_t *)((uint8_t *)(uintptr_t)avt2);
            CALL_THIS(afn2, alloc, s54);
        }

        uint32_t ix2 = *s54;
        {
            uint32_t mvt = *(uint32_t *)m2;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m2, ix2, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(m2 + 0x28);
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix2 * 4u) = 0;
        }

        uint32_t tbl2 = *(uint32_t *)(m2 + 0x60);
        uint32_t obj2 = *(uint32_t *)((uint8_t *)(uintptr_t)tbl2 + ix2 * 8u + 4u);
        uint32_t avt3 = *(uint32_t *)argp;
        uint32_t fn8 = *(uint32_t *)((uint8_t *)(uintptr_t)avt3 + 8);
        int32_t y2 = (int32_t)*s24 - step;
        CALL_THIS(fn8, argp, obj2, *s20, y2, s30, 0, 0);
    } else {
        uint32_t old38u = *s38;
        *s48 = *s48 - (uint32_t)d;
        *s3c = *s3c - (uint32_t)d;
        *s30 = (uint32_t)((int32_t)old38u / 2);
        *s4c = *s4c - (uint32_t)d;
        *s38 = old38u - (uint32_t)d;
        *s14 = 1;

        uint8_t *m2 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m2 + 0x50);
            uint32_t avt = *(uint32_t *)alloc;
            uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
            CALL_THIS(afn, alloc, s14);
        }

        uint32_t ix1 = *s14;
        {
            uint32_t mvt = *(uint32_t *)m2;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m2, ix1, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(m2 + 0x28);
            argp = (uint8_t *)(uintptr_t)*s54;
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix1 * 4u) = 0;
        }

        uint32_t tbl = *(uint32_t *)(m2 + 0x60);
        uint32_t obj1 = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + ix1 * 8u + 4u);
        uint32_t avt = *(uint32_t *)argp;
        uint32_t fn10 = *(uint32_t *)((uint8_t *)(uintptr_t)avt + 0x10);
        CALL_THIS(fn10, argp, obj1, *s20, *s24, 0x80u, s40, 0, 0);

        *s54 = *s18;
        m2 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m2 + 0x50);
            uint32_t avt2 = *(uint32_t *)alloc;
            uint32_t afn2 = *(uint32_t *)((uint8_t *)(uintptr_t)avt2);
            CALL_THIS(afn2, alloc, s54);
        }

        uint32_t ix2 = *s54;
        {
            uint32_t mvt = *(uint32_t *)m2;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m2, ix2, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(m2 + 0x28);
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix2 * 4u) = 0;
        }

        uint32_t tbl2 = *(uint32_t *)(m2 + 0x60);
        uint32_t obj2 = *(uint32_t *)((uint8_t *)(uintptr_t)tbl2 + ix2 * 8u + 4u);
        uint32_t avt2 = *(uint32_t *)argp;
        uint32_t fn8 = *(uint32_t *)((uint8_t *)(uintptr_t)avt2 + 8);
        int32_t x2 = (int32_t)*s20 - step;
        int32_t y2 = (int32_t)*s24 - step;
        CALL_THIS(fn8, argp, obj2, x2, y2, s30, 0, 0);
    }

    uint32_t w1 = *(uint16_t *)(self + 0x24);
    uint32_t a1b = w1 & 1u;
    uint32_t a2b = (w1 >> 1) & 0x1fu;
    uint64_t q2 = CALL_CDECL64(0x45c280, a1b, a2b, 0);
    uint32_t low2 = (uint32_t)q2;
    uint32_t high2 = (uint32_t)(q2 >> 32);

    *s28 = low2;

    int32_t low2s = (int32_t)low2;
    int32_t highcoord = (int32_t)high2 - step;
    int32_t lowcoord = low2s + ((low2s >= 0x190) ? step : -step);

    *s2c = (uint32_t)highcoord;
    *(int32_t *)(self + 0x3c) = highcoord;
    *(int32_t *)(self + 0x38) = lowcoord;

    int32_t f3c = *(int32_t *)(self + 0x3c);
    *(int32_t *)(self + 0x28) = lowcoord;
    *(int32_t *)(self + 0x30) = lowcoord;
    *(int32_t *)(self + 0x34) = f3c;

    uint32_t type2 = *(uint32_t *)(self + 0x18);
    *(uint8_t *)(self + 0x22) = 1;
    *(int32_t *)(self + 0x2c) = f3c;

    if (type2 == 7) {
        int32_t height = GAME_VAR(int32_t, 0x5f3008);
        int32_t width = GAME_VAR(int32_t, 0x5f3004);
        *s1c = (uint32_t)height;
        int32_t angle = *(int32_t *)(self + 0x1c);
        *s18 = (uint32_t)width;

        int32_t ev = (angle < 0x80) ? angle : (0x100 - angle);
        uint32_t prod = (uint32_t)ev * (uint32_t)width;
        int32_t off = sar32((int32_t)prod, 7);
        *s54 = (uint32_t)off;
        if (lowcoord < 0x190) {
            off = -off;
            *s54 = (uint32_t)off;
        }

        int call_before = (angle >= 0x80);
        if (call_before) {
            CALL_THIS(0x418ef0, self, argp);
        }

        uint8_t *m3 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f2ff4);
        *s14 = *(uint32_t *)(self + 0xbc);
        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m3 + 0x50);
            uint32_t avt = *(uint32_t *)alloc;
            uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
            CALL_THIS(afn, alloc, s14);
        }

        uint32_t ix = *s14;
        {
            uint32_t mvt = *(uint32_t *)m3;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m3, ix, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(m3 + 0x28);
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix * 4u) = 0;
        }

        uint8_t g = GAME_VAR(uint8_t, 0x00a54e5c);
        uint32_t ww = *(uint16_t *)(self + 0x24);
        uint32_t bit = (((uint32_t)(uint8_t)~g) & 1u) ^ (((uint32_t)(uint8_t)~ww) & 1u);
        uint32_t rot = (((bit * 5u) * 9u) << 2);

        int32_t hhalf = height / 2;
        int32_t off4 = off / 4;
        int32_t y = (int32_t)*s2c - hhalf - off4;

        int32_t whalf = width / 2;
        int32_t x = lowcoord - whalf - off;

        uint32_t tbl = *(uint32_t *)(m3 + 0x60);
        uint32_t obj = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + ix * 8u + 4u);
        CALL_CDECL(0x4226c0, argp, obj, x, y, rot, 0x10000);

        if (!call_before) {
            CALL_THIS(0x418ef0, self, argp);
        }
    } else if (type2 == 8) {
        if ((int32_t)*s10 > 1) {
            int32_t height = GAME_VAR(int32_t, 0x5f3008);
            int32_t width = GAME_VAR(int32_t, 0x5f3004);
            *s1c = (uint32_t)height;
            *s18 = (uint32_t)width;
            *s54 = 0;

            uint8_t *m3 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f2ff4);
            {
                uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(m3 + 0x50);
                uint32_t avt = *(uint32_t *)alloc;
                uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
                CALL_THIS(afn, alloc, s54);
            }

            uint32_t ix = *s54;
            {
                uint32_t mvt = *(uint32_t *)m3;
                CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), m3, ix, 0xffffffffu);
                uint32_t arr = *(uint32_t *)(m3 + 0x28);
                *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix * 4u) = 0;
            }

            uint8_t g = GAME_VAR(uint8_t, 0x00a54e5c);
            uint32_t ww = *(uint16_t *)(self + 0x24);
            uint32_t bit = (((uint32_t)(uint8_t)~g) & 1u) ^ (((uint32_t)(uint8_t)~ww) & 1u);
            uint32_t rot = (((bit * 5u) * 9u) << 2);

            int32_t hhalf = height / 2;
            int32_t y = (int32_t)*s2c - hhalf;

            int32_t whalf = width / 2;
            int32_t x = lowcoord - whalf;

            uint32_t tbl = *(uint32_t *)(m3 + 0x60);
            uint32_t obj = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + ix * 8u + 4u);
            CALL_CDECL(0x4226c0, argp, obj, x, y, rot, 0x10000);
        }
        CALL_THIS(0x418ef0, self, argp);
    } else {
        CALL_THIS(0x418ef0, self, argp);
    }

    uint16_t ax2 = *(uint16_t *)(self + 0x24);
    ax2 = (uint16_t)(ax2 & 0x3eu);
    if (ax2 == 0x1c || ax2 == 0x1a) {
        uint8_t *mf = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33ec);
        int32_t height = GAME_VAR(int32_t, 0x5f3008);
        int32_t width = GAME_VAR(int32_t, 0x5f3004);

        *s2c = (uint32_t)height;
        *s54 = 0;

        {
            uint8_t *alloc = (uint8_t *)(uintptr_t)*(uint32_t *)(mf + 0x50);
            uint32_t avt = *(uint32_t *)alloc;
            uint32_t afn = *(uint32_t *)((uint8_t *)(uintptr_t)avt);
            CALL_THIS(afn, alloc, s54);
        }

        uint32_t ix = *s54;
        {
            uint32_t mvt = *(uint32_t *)mf;
            CALL_THIS(*(uint32_t *)((uint8_t *)(uintptr_t)mvt + 8), mf, ix, 0xffffffffu);
            uint32_t arr = *(uint32_t *)(mf + 0x28);
            *(uint32_t *)((uint8_t *)(uintptr_t)arr + ix * 4u) = 0;
        }

        uint32_t tbl = *(uint32_t *)(mf + 0x60);
        uint32_t obj = *(uint32_t *)((uint8_t *)(uintptr_t)tbl + ix * 8u + 4u);
        *(uint32_t *)(self + 0xb0) = obj;

        uint32_t p8 = *(uint32_t *)(mf + 8);
        int32_t val = *(int32_t *)((uint8_t *)(uintptr_t)p8 + 4);
        *(int32_t *)(self + 0xb4) = val;
        if (val == 0) {
            val = 10;
        }
        *(int32_t *)(self + 0xb4) = val;

        int32_t initialY = (int32_t)*s24;
        int32_t yarg = height + initialY;
        int32_t width_half = width / 2;
        int32_t xarg = width_half + (int32_t)*s20 + 7;

        CALL_THIS(0x4803c0, self + 0xac, argp, xarg, yarg, *s10, 0, 7);
    }
}
