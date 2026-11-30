#include "../decomp.h"

/* constructs a UI object: formats a caption from a string table entry, sets it, and positions it centred on (a3, a4) */
GAME_FN(0x4734c0, THISCALL, uint32_t, sub_4734c0_4734c0, (uint8_t *self, uint32_t a1, uint32_t a2, int32_t a3, int32_t a4)) {
    uint32_t tmp1[4];
    uint32_t tmp2[4];
    uint32_t buf[4];
    uint32_t x;
    int32_t w, h;
    uint8_t *obj = self + 0x10;
    uint32_t s;
    uint32_t r1, r2;
    uint32_t *o2;
    uint32_t *vt;

    CALL_THIS(0x461480, self);
    CALL_STD(0x5c3e67, (uint32_t)(self + 0xf0), 0xc8, 2, 0x447960, 0x448080);
    FIELD(uint32_t, self, 0x284) = a1;
    FIELD(uint32_t, self, 0) = 0x5db8f0;
    FIELD(uint32_t, self, 0x9c) = a2;
    s = GAME_VAR(uint32_t, 0x5f334c + (a1 << 4));
    if (s == 0) {
        s = 0x5da40c;
    }
    r1 = CALL_THIS(0x40e960, tmp1, (const char *)s, (uint8_t *)&a1);
    r2 = CALL_THIS(0x40e960, tmp2, (const char *)0x5eb5e0, (uint8_t *)&a2);
    CALL_CDECL(0x40eed0, (uint8_t *)buf, r2, r1);
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, buf[0], buf[1], buf[2], buf[3]);
    CALL_THIS(0x402850, (uint32_t)tmp2, 1);
    CALL_THIS(0x402850, (uint32_t)tmp1, 1);

    x = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, self, 0xc) = 0xbbb;
    o2 = FIELD(uint32_t *, obj, 0x50);
    CALL_THIS(((uint32_t *)*o2)[0], o2, (uint32_t)&x);
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[2], obj, x, 0xffffffff);
    FIELD(uint32_t *, obj, 0x28)[x] = 0;
    o2 = (uint32_t *)FIELD(uint32_t *, obj, 0x60)[x * 2 + 1];
    CALL_THIS(((uint32_t *)*o2)[14], o2, (uint32_t)&w, (uint32_t)&h);
    FIELD(int32_t, self, 0xa0) = a3 - w / 2;
    FIELD(int32_t, self, 0xa4) = a4 - h / 2;
    CALL_THIS(0x473800, self, (int32_t)FIELD(uint32_t, self, 0x284));
    FIELD(uint32_t, self, 0x280) = 0xffffffff;
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint32_t, self, 0xc4) = 1;
    return (uint32_t)self;
}
