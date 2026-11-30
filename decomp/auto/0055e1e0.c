#include "../decomp.h"

/* destructor-like teardown: resets vtable, unregisters from lookup store, releases shared ref and refcounted string */
GAME_FN(0x55e1e0, THISCALL, void, sub_55e1e0_55e1e0, (void *self)) {
    uint32_t loc24;
    uint32_t loc20;
    uint32_t loc14;
    uint32_t loc1c;
    uint32_t *r1, *r2;
    uint32_t a, b;
    uint32_t sub;
    uint32_t cur;

    FIELD(uint32_t, self, 0) = 0x5dcd08;
    CALL_THIS(0x55e8b0, self);
    loc24 = (uint32_t)self;
    r1 = (uint32_t *)CALL_THIS(0x55fbf0, 0xa536f8, (uint32_t)&loc1c, (uint32_t)&loc24);
    r2 = (uint32_t *)CALL_THIS(0x55fbd0, 0xa536f8, (uint32_t)&loc14, (uint32_t)&loc24);
    b = *r1;
    a = *r2;
    loc20 = 0;
    CALL_CDECL(0x55fd70, a, b, (uint32_t)&loc20, loc14);
    {
        uint32_t loc10;
        CALL_THIS(0x55f140, 0xa536f8, (uint32_t)&loc10, a, b);
    }

    GAME_VAR(uint32_t, 0x5f6d68) = GAME_VAR(uint32_t, 0x5f6d68) - 1;
    if (GAME_VAR(uint32_t, 0x5f6d68) == 0) {
        uint8_t flag = GAME_VAR(uint8_t, 0x5f6d60);
        GAME_VAR(uint8_t, 0x5f6d60) = 0;
        if (flag == 0) {
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
        } else {
            uint32_t *obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f6d64);
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[1], obj, 1);
            }
        }
    }

    sub = (uint32_t)self + 0x28;
    FIELD(uint32_t, sub, 0) = 0x5dbe40;
    cur = FIELD(uint32_t, sub, 8);
    if (cur != 0) {
        if (cur == sub) {
            uint32_t *obj = (uint32_t *)FIELD(uint32_t, sub, 4);
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            FIELD(uint32_t, cur, 0xc) = FIELD(uint32_t, sub, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, sub, 0xc), 8) = FIELD(uint32_t, sub, 8);
        }
        FIELD(uint32_t, sub, 0xc) = 0;
        FIELD(uint32_t, sub, 8) = 0;
    }
    FIELD(uint32_t, sub, 4) = 0;
    FIELD(uint32_t, sub, 0) = 0x5da448;

    cur = FIELD(uint32_t, self, 0xc);
    if (cur != 0) {
        uint8_t c = FIELD(uint8_t, cur - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, cur - 1);
        } else {
            FIELD(uint8_t, cur - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0) = 0x5dc13c;
}
