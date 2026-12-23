#include "../decomp.h"

/* constructs the global game state object and its many subobjects */
GAME_FN(0x483da0, THISCALL, uint32_t, MainState_Ctor_483da0, (uint8_t *self)) {
    uint8_t alloc_storage[2];
    uint32_t tmp[4];

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5db238;
    CALL_THIS(0x417f80, self + 0x10);
    CALL_THIS(0x44c710, self + 0x6c);
    FIELD(uint32_t, self, 0x10) = 0x5da4b0;
    FIELD(uint8_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    alloc_storage[0] = ORIG_STACK(uint8_t, 0x12);
    alloc_storage[1] = ORIG_STACK(uint8_t, 0x13);
    CALL_THIS(0x486050, self + 0x8c, &alloc_storage[0]);
    FIELD(uint32_t, self, 0x10) = 0x5da45c;
    FIELD(uint32_t, self, 0x9c) = 0x5da888;

    uint32_t old = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;
    if (old == 0) {
        uint32_t p = CALL_CDECL(0x54a1d0, 0x8c);
        uint32_t o;
        if (p == 0) {
            o = 0;
        } else {
            o = CALL_THIS(0x41ae80, p);
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = o;

        p = CALL_CDECL(0x54a1d0, 0x8c);
        if (p == 0) {
            o = 0;
        } else {
            o = CALL_THIS(0x41ae80, p);
        }
        GAME_VAR(uint32_t, 0x5f2ff4) = o;

        *(uint8_t *)tmp = alloc_storage[0];
        CALL_THIS(0x402850, (uint8_t *)tmp, 0);

        const uint8_t *path1 = (const uint8_t *)0x5eb89c;
        uint32_t len = 0;
        while (path1[len] != 0) {
            len++;
        }
        CALL_THIS(0x412b10, (uint8_t *)tmp, path1, len);

        uint32_t obj1 = GAME_VAR(uint32_t, 0x5f2ff8);
        uint32_t vt1 = *(uint32_t *)obj1;
        uint32_t fn1 = *(uint32_t *)vt1;
        CALL_THIS(fn1, obj1, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL_THIS(0x40e960, (uint8_t *)tmp, (const uint8_t *)0x5eb884, &alloc_storage[1]);

        uint32_t obj2 = GAME_VAR(uint32_t, 0x5f2ff4);
        uint32_t vt2 = *(uint32_t *)obj2;
        uint32_t fn2 = *(uint32_t *)vt2;
        CALL_THIS(fn2, obj2, tmp[0], tmp[1], tmp[2], tmp[3]);

        uint32_t r1 = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f2ff8), 0);
        uint32_t rvt1 = *(uint32_t *)r1;
        uint32_t rfn1 = *(uint32_t *)(rvt1 + 0x38);
        CALL_THIS(rfn1, r1, (uint32_t)0x5f2ffc, (uint32_t)0x5f3000);

        uint32_t r2 = CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f2ff4), 0);
        uint32_t rvt2 = *(uint32_t *)r2;
        uint32_t rfn2 = *(uint32_t *)(rvt2 + 0x38);
        CALL_THIS(rfn2, r2, (uint32_t)0x5f3004, (uint32_t)0x5f3008);
    }

    CALL_THIS(0x46ee40, self + 0xa0);
    CALL_THIS(0x46bae0, self + 0x48c);
    CALL_THIS(0x4a9cc0, self + 0x5254);
    CALL_THIS(0x4a9cc0, self + 0x52dc);
    CALL_THIS(0x463420, self + 0x536c);

    FIELD(uint32_t, self, 0x5f6c) = 0;
    FIELD(uint32_t, self, 0x5f68) = 0x5dbc78;
    FIELD(uint32_t, self, 0x5f74) = 0;
    FIELD(uint32_t, self, 0x5f70) = 0;

    CALL_THIS(0x45cf80, self + 0x5f78, 1);
    CALL_THIS(0x41ae80, self + 0x5f88);
    CALL_THIS(0x486020, self + 0x6014, 0, 0);

    FIELD(uint32_t, self, 0x6028) = 0;
    FIELD(uint32_t, self, 0x6030) = 0;
    FIELD(uint8_t, self, 0x603d) = 0;
    FIELD(uint32_t, self, 0x5f78) = 0x5dafdc;
    FIELD(uint8_t, self, 0x6038) = 1;
    FIELD(uint8_t, self, 0x6039) = 0;
    FIELD(uint8_t, self, 0x6034) = 0;
    FIELD(uint8_t, self, 0x603a) = 0;
    FIELD(uint8_t, self, 0x6037) = 0;
    FIELD(uint8_t, self, 0x6035) = 0;
    FIELD(uint8_t, self, 0x603b) = 1;
    FIELD(uint8_t, self, 0x603c) = 0;

    CALL_THIS(0x447960, self + 0x6040);
    CALL_THIS(0x447960, self + 0x6108);
    CALL_THIS(0x448e00, self + 0x61d4, 0, 0);
    CALL_THIS(0x44c710, self + 0x61e4);

    GAME_VAR(uint32_t, 0x5f337c) = (uint32_t)(self + 0x61d4);
    FIELD(uint32_t, self, 0x00) = 0x5dbc58;
    return (uint32_t)self;
}
