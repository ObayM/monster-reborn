#include "../decomp.h"

/* construct and initialize the game object and its subsystems */
GAME_FN(0x474680, THISCALL, uint32_t, sub_474680,
        (uint8_t *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
         uint32_t p4, uint32_t p5, uint32_t p6))
{
    uint32_t byval[4];
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t vt, fn, r, s40, s30, objA, objB, objC;
    uint32_t t0, t1, t2, t3;
    uint32_t idx, idx2, cx, dx, ref, p0v, v14, v18, rbc;
    int32_t h1, h2;
    uint8_t b, c;
    uint8_t *p;

    FIELD(uint32_t, F, 0x24) = (uint32_t)self;
    CALL_THIS(0x461480, self);

    FIELD(uint32_t, F, 0x28) = (uint32_t)(self + 0xf0);
    CALL_THIS(0x41c1e0, self + 0xf0);

    FIELD(uint32_t, F, 0x2c) = (uint32_t)(self + 0x154);
    CALL_THIS(0x413890, self + 0x154);

    CALL_THIS(0x486050, self + 0x1d0, (uint32_t)(F + 0x13));

    FIELD(uint32_t, self, 0x154) = 0x5da45c;
    FIELD(uint32_t, self, 0xf0) = 0x5db950;

    CALL_STD(0x5c3e67, (uint32_t)(self + 0x1e8), 0xc8, 1, 0x447960, 0x448080);

    FIELD(uint32_t, F, 0x2c) = (uint32_t)(self + 0x2b4);
    FIELD(uint32_t, self, 0x2b4) = 0x5da8dc;
    CALL_THIS(0x41cc60, self + 0x2b8, 0, 0);
    FIELD(uint32_t, self, 0x2b4) = 0x5da8b4;

    {
        uint32_t gobj = GAME_VAR(uint32_t, 0x5f33d4);
        uint32_t gvt = FIELD(uint32_t, (uint8_t *)gobj, 0);
        fn = FIELD(uint32_t, (uint8_t *)gvt, 4);
        r = CALL_THIS(fn, (uint8_t *)gobj, (uint32_t)(F + 0x30));
        CALL_THIS(0x4433f0, self + 0x2b8, r);
    }

    FIELD(uint32_t, F, 0x30) = 0x5da9f0;
    CALL_THIS(0x443050, F + 0x30);
    FIELD(uint32_t, F, 0x30) = 0x5da448;

    CALL_THIS(0x4a9cc0, self + 0x2c8);

    p0v = FIELD(uint32_t, F, 0x60);
    FIELD(uint32_t, self, 0) = 0x5db930;
    FIELD(uint32_t, self, 0x9c) = p0v;

    s40 = CALL_THIS(0x40e960, F + 0x40, 0x5ec664, (uint32_t)(F + 0x60));
    s30 = CALL_THIS(0x40e960, F + 0x30, 0x5eb5e0, (uint32_t)(F + 0x13));

    FIELD(uint32_t, F, 0x2c) = (uint32_t)((uint8_t *)byval);
    CALL_CDECL(0x40eed0, (uint32_t)((uint8_t *)byval), s30, s40);

    t0 = *(uint32_t *)((uint8_t *)byval);
    t1 = *(uint32_t *)(((uint8_t *)byval + 4));
    t2 = *(uint32_t *)(((uint8_t *)byval + 8));
    t3 = *(uint32_t *)(((uint8_t *)byval + 12));
    vt = FIELD(uint32_t, self, 0x10);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0);
    CALL_THIS(fn, self + 0x10, t0, t1, t2, t3);

    CALL_THIS(0x402850, F + 0x30, 1);
    CALL_THIS(0x402850, F + 0x40, 1);

    FIELD(uint32_t, self, 0xc) = 0xbbb;
    objA = CALL_THIS(0x417f40, self + 0x10, 0);

    vt = FIELD(uint32_t, (uint8_t *)objA, 0);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0x38);
    CALL_THIS(fn, (uint8_t *)objA, (uint32_t)(F + 0x18), (uint32_t)(F + 0x14));

    v14 = FIELD(uint32_t, F, 0x14);
    v18 = FIELD(uint32_t, F, 0x18);
    vt = FIELD(uint32_t, self, 0x2c8);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0x68);
    CALL_THIS(fn, self + 0x2c8, v18, v14, 0);

    rbc = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, F, 0x60) = rbc;
    objB = FIELD(uint32_t, self, 0x60);

    vt = FIELD(uint32_t, (uint8_t *)objB, 0);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0);
    CALL_THIS(fn, (uint8_t *)objB, (uint32_t)(F + 0x60));

    idx = FIELD(uint32_t, F, 0x60);
    vt = FIELD(uint32_t, self, 0x10);
    fn = FIELD(uint32_t, (uint8_t *)vt, 8);
    CALL_THIS(fn, self + 0x10, idx, 0xffffffff);

    r = FIELD(uint32_t, self, 0x38);
    FIELD(uint32_t, (uint8_t *)r, idx * 4) = 0;

    r = FIELD(uint32_t, self, 0x70);
    idx2 = FIELD(uint32_t, F, 0x60);
    objC = FIELD(uint32_t, (uint8_t *)r, idx2 * 8 + 4);

    vt = FIELD(uint32_t, (uint8_t *)objC, 0);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0x38);
    CALL_THIS(fn, (uint8_t *)objC, (uint32_t)(F + 0x1c), (uint32_t)(F + 0x20));

    h1 = ((int32_t)FIELD(uint32_t, F, 0x1c)) / 2;
    cx = FIELD(uint32_t, F, 0x74) - (uint32_t)h1;
    h2 = ((int32_t)FIELD(uint32_t, F, 0x20)) / 2;
    dx = FIELD(uint32_t, F, 0x78) - (uint32_t)h2;

    b = FIELD(uint8_t, F, 0x64);

    FIELD(uint32_t, self, 0xa0) = cx;
    FIELD(uint32_t, F, 0x60) = (uint32_t)((uint8_t *)byval);
    FIELD(uint32_t, self, 0xa4) = dx;
    *(uint8_t *)((uint8_t *)byval) = b;

    CALL_THIS(0x402850, (uint8_t *)byval, 0);
    CALL_THIS(0x403f40, (uint8_t *)byval, (uint32_t)(F + 0x64), 0,
              GAME_VAR(uint32_t, 0x5da354));

    t0 = *(uint32_t *)((uint8_t *)byval);
    t1 = *(uint32_t *)(((uint8_t *)byval + 4));
    t2 = *(uint32_t *)(((uint8_t *)byval + 8));
    t3 = *(uint32_t *)(((uint8_t *)byval + 12));
    CALL_THIS(0x474ca0, self, t0, t1, t2, t3);

    ref = FIELD(uint32_t, F, 0x68);
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint32_t, self, 0xc4) = 1;

    if (ref != 0) {
        p = (uint8_t *)ref;
        c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }

    return (uint32_t)self;
}
