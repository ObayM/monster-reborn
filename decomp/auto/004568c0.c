#include "../decomp.h"

/* constructs the dice-effect object, its subobjects, path strings, and state fields */
static void Call64Store_45c140(volatile uint32_t *dst, uint32_t a, uint32_t b, uint32_t c) {
    unsigned long long r = CALL_CDECL64(0x45c140, a, b, c);
    dst[0] = (uint32_t)r;
    dst[1] = (uint32_t)(r >> 32);
}

GAME_FN(0x4568c0, THISCALL, uint32_t, DiceEffect_Ctor_4568c0, (uint8_t *self, uint16_t *arg1, uint32_t arg2)) {
    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t buf[4];
    uint8_t *sub = self + 0x20;
    uint32_t retA, retB, vtable, fn, p, w;
    uint8_t ref;

    CALL_THIS(0x45cf80, self, 1u);

    CALL_THIS(0x549520, sub);
    FIELD(uint32_t, sub, 0x00) = 0x5da504u;
    CALL_THIS(0x44c710, sub + 0x5c);
    FIELD(uint32_t, sub, 0x00) = 0x5da4b0u;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)(uint32_t)arg1;
    CALL_THIS(0x402850, sub + 0x7c, 0u);
    FIELD(uint32_t, sub, 0x00) = 0x5da45cu;

    FIELD(uint32_t, self, 0x00) = 0x5db3f4u;

    retA = CALL_THIS(0x40e960, (uint8_t *)strA, (const char *)0x5ebe14, &alloc1);
    retB = CALL_THIS(0x40e960, (uint8_t *)strB, (const char *)0x5eb5e0, &alloc2);

    CALL_CDECL(0x40eed0, (uint8_t *)buf, retB, retA);

    vtable = FIELD(uint32_t, sub, 0x00);
    fn = *(uint32_t *)vtable;
    CALL_THIS(fn, sub, buf[0], buf[1], buf[2], buf[3]);

    CALL_THIS(0x402850, (uint8_t *)strB, 1u);

    p = strA[1];
    if (p != 0) {
        ref = *(uint8_t *)(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, (uint8_t *)(p - 1));
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
        }
    }

    FIELD(uint32_t, self, 0x0c) = 0x110u;
    FIELD(uint32_t, self, 0x10) = 0xffffff00u;

    w = (uint32_t)*arg1;
    Call64Store_45c140((volatile uint32_t *)(self + 0x18), w & 1u, (w >> 1) & 0x1fu, (w >> 6) & 0xffu);
    FIELD(uint32_t, self, 0x14) = arg2;

    return (uint32_t)self;
}
