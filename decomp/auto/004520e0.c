#include "../decomp.h"

/* constructor for a card-list/effect object, initializing shared global lists once and local string tables */
GAME_FN(0x4520e0, THISCALL, uint32_t, sub_4520e0, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)) {
    uint32_t byval[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *tmp = (uint8_t *)byval;
    uint8_t *strB = frame + 0x1c;
    uint8_t *strA = frame + 0x2c;
    uint8_t *alloc11 = frame + 0x11;
    uint8_t *alloc12 = frame + 0x12;
    uint8_t *alloc13 = frame + 0x13;

    CALL_THIS(0x45cf80, self, 2);

    *(uint32_t *)(self + 0x14) = 0;
    *(uint32_t *)(self + 0x18) = 0;
    *(uint32_t *)(self + 0x34) = 0x5da888;

    uint32_t old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;

    if (old == 0) {
        uint32_t pa = CALL_CDECL(0x54a1d0, 0x8c);
        if (pa != 0) {
            CALL_THIS(0x413890, (uint8_t *)pa);
            CALL_THIS(0x486050, (uint8_t *)(pa + 0x7c), (uint32_t)alloc11);
            *(uint32_t *)pa = 0x5da45c;
        } else {
            pa = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = pa;

        uint32_t pbraw = CALL_CDECL(0x54a1d0, 0x8c);
        uint32_t pb;
        if (pbraw != 0) {
            pb = CALL_THIS(0x41ae80, (uint8_t *)pbraw);
        } else {
            pb = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = pb;

        tmp[0] = *(volatile uint8_t *)(frame + 0x4c);
        CALL_THIS(0x402850, tmp, 0);

        uint32_t n = 0;
        while (((const uint8_t *)0x5eb89c)[n] != 0) {
            n++;
        }
        CALL_THIS(0x412b10, tmp, (uint32_t)0x5eb89c, n);

        uint32_t oa = GAME_VAR(uint32_t, 0x5f2ff8);
        uint32_t vta = *(uint32_t *)oa;
        uint32_t t0 = ((uint32_t *)tmp)[0];
        uint32_t t1 = ((uint32_t *)tmp)[1];
        uint32_t t2 = ((uint32_t *)tmp)[2];
        uint32_t t3 = ((uint32_t *)tmp)[3];
        CALL_THIS(*(uint32_t *)vta, (uint8_t *)oa, t0, t1, t2, t3);

        CALL_THIS(0x40e960, tmp, (uint32_t)0x5eb884, (uint32_t)alloc12);

        uint32_t ob = GAME_VAR(uint32_t, 0x5f2ff4);
        uint32_t vtb = *(uint32_t *)ob;
        t0 = ((uint32_t *)tmp)[0];
        t1 = ((uint32_t *)tmp)[1];
        t2 = ((uint32_t *)tmp)[2];
        t3 = ((uint32_t *)tmp)[3];
        CALL_THIS(*(uint32_t *)vtb, (uint8_t *)ob, t0, t1, t2, t3);

        uint32_t r1 = CALL_THIS(0x417f40, (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8), 0);
        uint32_t vr1 = *(uint32_t *)r1;
        CALL_THIS(*(uint32_t *)(vr1 + 0x38), (uint8_t *)r1, (uint32_t)0x5f2ffc, (uint32_t)0x5f3000);

        uint32_t r2 = CALL_THIS(0x417f40, (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4), 0);
        uint32_t vr2 = *(uint32_t *)r2;
        CALL_THIS(*(uint32_t *)(vr2 + 0x38), (uint8_t *)r2, (uint32_t)0x5f3004, (uint32_t)0x5f3008);
    }

    uint8_t *esi = self + 0x38;
    CALL_THIS(0x417f80, esi);
    CALL_THIS(0x44c710, esi + 0x5c);
    *(uint32_t *)esi = 0x5da4b0;
    *(uint8_t *)(esi + 0x6c) = 0;
    *(uint32_t *)(esi + 0x78) = 0;
    *(uint32_t *)(esi + 0x74) = 0;
    *(uint32_t *)(esi + 0x70) = 0;
    CALL_THIS(0x486050, esi + 0x7c, (uint32_t)alloc12);
    *(uint32_t *)esi = 0x5da45c;

    *(uint32_t *)self = 0x5db364;
    uint32_t retA = CALL_THIS(0x40e960, strA, (uint32_t)0x5ebd98, (uint32_t)alloc11);
    uint32_t retB = CALL_THIS(0x40e960, strB, (uint32_t)0x5eb5e0, (uint32_t)alloc13);

    CALL_CDECL(0x40eed0, (uint32_t)tmp, retB, retA);

    uint32_t vte = *(uint32_t *)esi;
    uint32_t e0 = ((uint32_t *)tmp)[0];
    uint32_t e1 = ((uint32_t *)tmp)[1];
    uint32_t e2 = ((uint32_t *)tmp)[2];
    uint32_t e3 = ((uint32_t *)tmp)[3];
    CALL_THIS(*(uint32_t *)vte, esi, e0, e1, e2, e3);

    CALL_THIS(0x402850, strB, 1);
    CALL_THIS(0x402850, strA, 1);

    int32_t idx = 0;
    uint32_t vtl = *(uint32_t *)esi;
    int32_t count = (int32_t)CALL_THIS(*(uint32_t *)(vtl + 0x24), esi);
    if (count > 0) {
        do {
            uint32_t vt2 = *(uint32_t *)esi;
            CALL_THIS(*(uint32_t *)(vt2 + 8), esi, (uint32_t)idx, 0xffffffffu);
            idx++;
            uint32_t vt3 = *(uint32_t *)esi;
            count = (int32_t)CALL_THIS(*(uint32_t *)(vt3 + 0x24), esi);
        } while (idx < count);
    }

    uint32_t v1 = *(volatile uint32_t *)(frame + 0x4c);
    uint32_t v5 = *(volatile uint32_t *)(frame + 0x5c);
    uint32_t v2 = *(volatile uint32_t *)(frame + 0x50);
    *(volatile uint32_t *)(self + 0x10) = v1;
    uint32_t x = (v5 != 0) ? 1u : 0u;
    x += 2;
    *(volatile uint32_t *)(self + 0x24) = v2;
    uint32_t v3 = *(volatile uint32_t *)(frame + 0x54);
    *(volatile uint32_t *)(self + 0x20) = x;
    uint32_t v4 = *(volatile uint32_t *)(frame + 0x58);
    *(volatile uint32_t *)(self + 0x28) = v3;
    *(volatile uint32_t *)(self + 0x2c) = v4;
    *(volatile uint32_t *)(self + 0x30) = v5;

    uint32_t g = GAME_VAR(uint32_t, 0x5f3400);
    if (g != 0 && *(uint8_t *)(g + 4) == 0) {
        *(uint8_t *)(g + 5) = 1;
        uint32_t g2 = GAME_VAR(uint32_t, 0x5f3400);
        *(uint32_t *)(g2 + 8) = 0;
        uint32_t g3 = GAME_VAR(uint32_t, 0x5f3400);
        *(uint32_t *)(g3 + 0x10) = 0x20;
    }

    return (uint32_t)self;
}
