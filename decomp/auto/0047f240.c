#include "../decomp.h"

/* draws a three-part number/time display (A/1000, B split into 10000s/100s/ones) using sprite-like objects and rect clipping */
static uint32_t vfn_47f240(uint32_t obj, int idx) {
    return ((uint32_t *)*(uint32_t *)obj)[idx];
}

GAME_FN(0x47f240, THISCALL, uint32_t, sub_47f240, (uint8_t *self, uint32_t arg)) {
    uint8_t *ebx = self + 0x370;
    uint32_t esi = (uint32_t)(self + 0x37c);
    uint32_t v10, v14, v18, v1c, v20, v24, v28, v2c, v30, v34;
    uint32_t rect[4];
    int32_t A, B, ebp;
    uint32_t p, r, elem;

    v10 = 0xb;
    {
        uint32_t o = FIELD(uint32_t, self, 0x3cc);
        CALL_THIS(vfn_47f240(o, 0), o, (uint32_t)&v10);
    }
    CALL_THIS(vfn_47f240(esi, 2), esi, v10, 0xffffffff);
    v14 = 0xc;
    FIELD(uint32_t *, (uint8_t *)esi, 0x28)[v10] = 0;
    elem = FIELD(uint32_t *, (uint8_t *)esi, 0x60)[v10 * 2 + 1];
    FIELD(uint32_t, ebx, 8) = 0xa;
    FIELD(uint32_t, ebx, 4) = elem;

    {
        uint8_t *o384 = FIELD(uint8_t *, self, 0x384);
        A = FIELD(int32_t, o384, 0x5c);
        B = FIELD(int32_t, o384, 0x64);
    }
    v2c = (uint32_t)B;
    v10 = (uint32_t)(A / 1000);
    ebp = A % 1000;
    v1c = (uint32_t)(B / 10000);
    v28 = (uint32_t)((B / 100) % 100);
    v20 = (uint32_t)(B % 100);

    {
        uint32_t o = FIELD(uint32_t, (uint8_t *)esi, 0x50);
        CALL_THIS(vfn_47f240(o, 0), o, (uint32_t)&v14);
    }
    CALL_THIS(vfn_47f240(esi, 2), esi, v14, 0xffffffff);
    FIELD(uint32_t *, (uint8_t *)esi, 0x28)[v14] = 0;
    elem = FIELD(uint32_t *, (uint8_t *)esi, 0x60)[v14 * 2 + 1];
    CALL_THIS(vfn_47f240(elem, 0x38 / 4), elem, (uint32_t)&v34, (uint32_t)&v18);
    r = CALL(sub_4801e0, (uint32_t)ebx);
    {
        int32_t d = (int32_t)v18 - (int32_t)r;
        v24 = (uint32_t)(-(d / 2));
    }

    p = arg;
    if (GAME_VAR(uint8_t, 0x5f2fb4) & 0x40) {
        r = CALL_FAST(AT_sub_4803c0, (uint32_t)ebx, p, p, v10, (uint32_t)ebp,
                      FIELD(uint32_t, self, 0x434), 0, 0);
        v10 = r - v1c;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0, 0, v1c, v18);
        v14 = 0xc;
        {
            uint32_t o = FIELD(uint32_t, (uint8_t *)esi, 0x50);
            CALL_THIS(vfn_47f240(o, 0), o, (uint32_t)&v14);
        }
        CALL_THIS(vfn_47f240(esi, 2), esi, v14, 0xffffffff);
        FIELD(uint32_t *, (uint8_t *)esi, 0x28)[v14] = 0;
        elem = FIELD(uint32_t *, (uint8_t *)esi, 0x60)[v14 * 2 + 1];
        CALL_THIS(vfn_47f240(p, 2), p, elem, v10, v24 + (uint32_t)ebp, (uint32_t)rect, 0, 0);
        return CALL_FAST(AT_sub_4803c0, (uint32_t)ebx, p, p, v10, (uint32_t)ebp,
                         FIELD(uint32_t, self, 0x430), 0, 0);
    } else {
        int32_t q = (int32_t)(FIELD(uint32_t, self, 0x430) * 1000u) / FIELD(int32_t, self, 0x434);
        uint32_t left, right;
        v10 = v10 - v20;
        left = v28 + v1c;
        right = v20 + v28 + v1c;
        v2c = (uint32_t)q;
        v30 = left;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, left, 0, right, v18);
        v14 = 0xc;
        {
            uint32_t o = FIELD(uint32_t, (uint8_t *)esi, 0x50);
            CALL_THIS(vfn_47f240(o, 0), o, (uint32_t)&v14);
        }
        CALL_THIS(vfn_47f240(esi, 2), esi, v14, 0xffffffff);
        FIELD(uint32_t *, (uint8_t *)esi, 0x28)[v14] = 0;
        v24 = v24 + (uint32_t)ebp;
        elem = FIELD(uint32_t *, (uint8_t *)esi, 0x60)[v14 * 2 + 1];
        CALL_THIS(vfn_47f240(p, 2), p, elem, v10, v24, (uint32_t)rect, 0, 0);
        r = CALL_FAST(AT_sub_4803c0, (uint32_t)ebx, v10, p, v10, (uint32_t)ebp,
                      (uint32_t)(q % 10), 0, 0);
        v10 = r - v28;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, v1c, 0, v30, v18);
        arg = 0xc;
        {
            uint32_t o = FIELD(uint32_t, (uint8_t *)esi, 0x50);
            CALL_THIS(vfn_47f240(o, 0), o, (uint32_t)&arg);
        }
        CALL_THIS(vfn_47f240(esi, 2), esi, arg, 0xffffffff);
        FIELD(uint32_t *, (uint8_t *)esi, 0x28)[arg] = 0;
        elem = FIELD(uint32_t *, (uint8_t *)esi, 0x60)[arg * 2 + 1];
        CALL_THIS(vfn_47f240(p, 2), p, elem, v10, v24, (uint32_t)rect, 0, 0);
        return CALL_FAST(AT_sub_4803c0, (uint32_t)ebx, (uint32_t)(q / 10), p, v10, (uint32_t)ebp,
                         (uint32_t)(q / 10), 0, 0);
    }
}
