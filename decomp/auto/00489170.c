#include "../decomp.h"

#define P_(x) ((uint32_t)(uintptr_t)(x))
#define VT_(o, off) (((uint32_t *)*(uint32_t *)(o))[(off) / 4])
#define SEL_(slotp) do { \
    uint32_t o50_ = FIELD(uint32_t, esi, 0x50); \
    CALL_THIS(VT_(o50_, 0), o50_, P_(slotp)); \
    CALL_THIS(VT_(esi, 8), esi, *(slotp), 0xffffffffu); \
    FIELD(uint32_t *, esi, 0x28)[*(slotp)] = 0; \
} while (0)

/* animates the sprite group for a transition, driven by the time value from the given object */
GAME_FN(0x489170, THISCALL, void, sub_489170_489170, (uint8_t *self, uint32_t *obj, int32_t val)) {
    uint8_t *esi = self + 0x24;
    uint32_t f[16];
    uint32_t *vt = (uint32_t *)*obj;
    uint32_t idx;
    int32_t a1, a2, x;
    uint32_t b;
    uint32_t spr1;

    idx = CALL_THIS(0x417f40, esi, 5);
    CALL_THIS(vt[3], obj, idx, 0, 0, 0, 0, 0);

    if (val >= 0x80) {
        int32_t tm = FIELD(int32_t, FIELD(uint8_t *, self, 0x2c), 0x34);
        int32_t q = tm / 1000;
        int32_t r = tm % 1000;
        int32_t c = (int32_t)((uint32_t)val * 4u - 0x200u);
        uint32_t spr;
        uint32_t slot = 6;
        f[12] = (uint32_t)q;
        val = 0x100;
        if (!(c > 0x100)) val = c;
        SEL_(&slot);
        spr = FIELD(uint32_t *, esi, 0x60)[slot * 2 + 1];
        CALL_THIS(VT_(obj, 0x48), obj, spr, (uint32_t)q, (uint32_t)r, (uint32_t)val, 0, 0, 0);
        if (FIELD(int32_t, self, 0x10) == 1 && FIELD(int32_t, self, 0x18) == 0xc0)
            FIELD(int32_t, self, 0x18) = 0x100;
        return;
    }

    a1 = (int32_t)((uint32_t)val + (uint32_t)val);
    a2 = (int32_t)((uint32_t)(0x80 - val) << 1);
    x = 0xa8;
    b = 0x16;
    do {
        uint32_t t, spr2, spr3, spr4;
        int32_t iv, d, m, blend, tv;
        uint32_t slot;

        val = (int32_t)(b - 1);
        SEL_(&val);
        spr1 = FIELD(uint32_t *, esi, 0x60)[(uint32_t)val * 2 + 1];
        FIELD(uint8_t, spr1, 0x7a) = 1;
        CALL_THIS(VT_(spr1, 0x38), spr1, P_(&f[8]), P_(&f[13]));

        t = FIELD(uint32_t, FIELD(uint8_t *, self, 0x2c) + x, 0xc);
        f[8] = 0x136;
        f[4] = b;
        f[12] = t;
        SEL_(&f[4]);
        spr2 = FIELD(uint32_t *, esi, 0x60)[f[4] * 2 + 1];
        CALL_THIS(VT_(spr2, 0x38), spr2, P_(&f[11]), P_(&f[14]));

        f[11] = 0x230;
        iv = (int32_t)t / 1000;
        d = iv - (int32_t)f[8];
        m = (int32_t)((uint32_t)d * (uint32_t)a1 + (uint32_t)(iv + 0x230) * (uint32_t)a2);
        blend = (m + ((m >> 31) & 0xff)) >> 8;
        f[9] = (uint32_t)blend;
        CALL_THIS(0x4b1160, spr1, 0);

        f[4] = b;
        SEL_(&f[4]);
        iv = iv - (int32_t)f[9];
        spr3 = FIELD(uint32_t *, esi, 0x60)[f[4] * 2 + 1];
        CALL_THIS(0x4ad9c0, spr1, spr3, (uint32_t)iv, 0, 0, 0, 0);

        f[4] = b + 1;
        SEL_(&f[4]);
        spr4 = FIELD(uint32_t *, esi, 0x60)[f[4] * 2 + 1];
        CALL_THIS(VT_(spr1, 0x94), spr1, spr4, 0, 0xff, 0, 0xff, 0);

        tv = (int32_t)f[12];
        CALL_THIS(VT_(obj, 0x9c), obj, spr1, f[9], (uint32_t)(tv % 1000), 0, 0, 0);

        x += 0x18;
        a2 -= 0x10;
        a1 += 0x10;
        b += 3;
        (void)slot;
    } while (x < 0xd8);
}
