#include "../decomp.h"

static int32_t sub_453560_half(int32_t v) { return v / 2; }
static int32_t sub_453560_div256(int32_t v) { return v / 256; }

/* draws/positions two selected objects depending on the state field */
GAME_FN(0x453560, THISCALL, uint32_t, ShuffleEffect_Draw, (uint8_t *self, uint8_t *argObj))
{
    uint8_t *S = (uint8_t *)guest_frame();
    uint32_t center = GAME_VAR(uint32_t, 0x5db570);
    uint32_t vt, fn, obj, base, idx, vtE;

    FIELD(uint32_t, S, 0x10) = 0;
    FIELD(uint32_t, S, 0x30) = center;

    obj = FIELD(uint32_t, self, 0x68);
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 0);
    CALL_THIS(fn, (void *)obj, (void *)(S + 0x10));

    idx = FIELD(uint32_t, S, 0x10);
    vtE = FIELD(uint32_t, self + 0x18, 0);
    fn = FIELD(uint32_t, (void *)vtE, 0x08);
    CALL_THIS(fn, self + 0x18, idx, 0xffffffffu);

    base = FIELD(uint32_t, self, 0x40);
    idx = FIELD(uint32_t, S, 0x10);
    FIELD(uint32_t, (void *)base, idx * 4) = 0;

    base = FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, (void *)base, idx * 8 + 4);
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 0x38);
    CALL_THIS(fn, (void *)obj, (void *)(S + 0x1c), (void *)(S + 0x18));

    {
        int32_t st = FIELD(int32_t, self, 0x14);
        int32_t q = st / 8;
        int32_t rem = q % 5;
        FIELD(uint32_t, S, 0x10) = (uint32_t)(rem + 1);
    }

    obj = FIELD(uint32_t, self, 0x68);
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 0);
    CALL_THIS(fn, (void *)obj, (void *)(S + 0x10));

    idx = FIELD(uint32_t, S, 0x10);
    vtE = FIELD(uint32_t, self + 0x18, 0);
    fn = FIELD(uint32_t, (void *)vtE, 0x08);
    CALL_THIS(fn, self + 0x18, idx, 0xffffffffu);

    base = FIELD(uint32_t, self, 0x40);
    idx = FIELD(uint32_t, S, 0x10);
    FIELD(uint32_t, (void *)base, idx * 4) = 0;

    base = FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, (void *)base, idx * 8 + 4);
    FIELD(uint32_t, S, 0x24) = obj;
    vt = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)vt, 0x38);
    CALL_THIS(fn, (void *)obj, (void *)(S + 0x20), (void *)(S + 0x2c));

    {
        int32_t state = FIELD(int32_t, self, 0x14);

        if (state >= 0x40 && state <= 0x100) {
            if ((state & 0x3f) == 0) {
                CALL(Sound_Play, 0x1000000fu, 0);
            }

            FIELD(uint32_t, S, 0x10) = 0;
            obj = FIELD(uint32_t, self, 0x68);
            vt = FIELD(uint32_t, (void *)obj, 0);
            fn = FIELD(uint32_t, (void *)vt, 0);
            CALL_THIS(fn, (void *)obj, (void *)(S + 0x10));

            idx = FIELD(uint32_t, S, 0x10);
            vtE = FIELD(uint32_t, self + 0x18, 0);
            fn = FIELD(uint32_t, (void *)vtE, 0x08);
            CALL_THIS(fn, self + 0x18, idx, 0xffffffffu);

            base = FIELD(uint32_t, self, 0x40);
            idx = FIELD(uint32_t, S, 0x10);
            FIELD(uint32_t, (void *)base, idx * 4) = 0;

            {
                int32_t v1c = FIELD(int32_t, S, 0x1c);
                int32_t v18 = FIELD(int32_t, S, 0x18);
                uint32_t x1 = center - (uint32_t)sub_453560_half(v1c);
                uint32_t y1 = 0x12cu - (uint32_t)sub_453560_half(v18);
                base = FIELD(uint32_t, self, 0x78);
                idx = FIELD(uint32_t, S, 0x10);
                obj = FIELD(uint32_t, (void *)base, idx * 8 + 4);
                vt = FIELD(uint32_t, argObj, 0);
                fn = FIELD(uint32_t, (void *)vt, 0x4c);
                CALL_THIS(fn, argObj, (void *)obj, x1, y1, 0, 0, 0);
            }

            {
                int32_t v20 = FIELD(int32_t, S, 0x20);
                int32_t v18 = FIELD(int32_t, S, 0x18);
                uint32_t x2 = center - (uint32_t)sub_453560_half(v20);
                uint32_t y2 = 0x146u - (uint32_t)sub_453560_half(v18);
                uint32_t obj2 = FIELD(uint32_t, S, 0x24);
                vt = FIELD(uint32_t, argObj, 0);
                fn = FIELD(uint32_t, (void *)vt, 0x4c);
                return CALL_THIS(fn, argObj, (void *)obj2, x2, y2, 0, 0, 0);
            }
        } else {
            uint64_t r = CALL64(Place_GetScreenPos, FIELD(uint32_t, self, 0x10), 0xd, 0);
            int32_t state2 = FIELD(int32_t, self, 0x14);
            uint32_t lo = (uint32_t)r;
            uint32_t hi = (uint32_t)(r >> 32);
            uint32_t e, scaled, factor, prod_lo, prod_hi;
            uint32_t prod30, prod34, x_base, y_base, scaled2;
            int32_t half_scaled, coeff, quot_lo, quot_hi, s30, s34;
            uint32_t x, y;

            FIELD(uint32_t, S, 0x10) = lo;
            FIELD(uint32_t, S, 0x14) = hi;

            e = (state2 > 0x100) ? (0x140u - (uint32_t)state2) : (uint32_t)state2;
            scaled = e * 4u;
            FIELD(uint32_t, S, 0x28) = scaled;

            half_scaled = ((int32_t)scaled) / 2;
            factor = 0x100u - scaled;

            prod_lo = (lo - center) * factor;
            FIELD(uint32_t, S, 0x24) = factor;
            FIELD(uint32_t, S, 0x10) = 0;

            quot_lo = sub_453560_div256((int32_t)prod_lo);
            prod_hi = (hi - 0x12cu) * factor;
            quot_hi = sub_453560_div256((int32_t)prod_hi);

            y_base = 0x12cu + (uint32_t)quot_hi;
            coeff = half_scaled + 0x80;

            prod30 = (uint32_t)coeff * FIELD(uint32_t, S, 0x1c);
            FIELD(uint32_t, S, 0x30) = (uint32_t)sub_453560_div256((int32_t)prod30);

            prod34 = (uint32_t)coeff * FIELD(uint32_t, S, 0x18);
            FIELD(uint32_t, S, 0x34) = (uint32_t)sub_453560_div256((int32_t)prod34);

            x_base = center + (uint32_t)quot_lo;

            obj = FIELD(uint32_t, self, 0x68);
            vt = FIELD(uint32_t, (void *)obj, 0);
            fn = FIELD(uint32_t, (void *)vt, 0);
            CALL_THIS(fn, (void *)obj, (void *)(S + 0x10));

            idx = FIELD(uint32_t, S, 0x10);
            vtE = FIELD(uint32_t, self + 0x18, 0);
            fn = FIELD(uint32_t, (void *)vtE, 0x08);
            CALL_THIS(fn, self + 0x18, idx, 0xffffffffu);

            base = FIELD(uint32_t, self, 0x40);
            idx = FIELD(uint32_t, S, 0x10);
            FIELD(uint32_t, (void *)base, idx * 4) = 0;

            s30 = FIELD(int32_t, S, 0x30);
            s34 = FIELD(int32_t, S, 0x34);
            x = x_base - (uint32_t)sub_453560_half(s30);
            y = y_base - (uint32_t)sub_453560_half(s34);
            scaled2 = FIELD(uint32_t, S, 0x28);

            base = FIELD(uint32_t, self, 0x78);
            idx = FIELD(uint32_t, S, 0x10);
            obj = FIELD(uint32_t, (void *)base, idx * 8 + 4);
            vt = FIELD(uint32_t, argObj, 0);
            fn = FIELD(uint32_t, (void *)vt, 0x48);
            return CALL_THIS(fn, argObj, (void *)obj, x, y, scaled2, 0, (void *)(S + 0x30), 0);
        }
    }
}
