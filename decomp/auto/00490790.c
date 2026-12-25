#include "../decomp.h"

/* destructor of an iostream-like object with a virtual base; resets members and runs the base-class dtor */
GAME_FN(0x490790, THISCALL, uint32_t, StreamObj_Dtor, (uint32_t *self)) {
    char *base = (char *)self;
    uint32_t *edi = (uint32_t *)(base + 0x20);
    int32_t off;
    uint32_t obj, p, cnt;
    uint8_t c, old;

    FIELD(uint32_t, base, 0) = 0x5dbea4;
    off = FIELD(int32_t, FIELD(uint32_t, base, 0x10), 4);
    FIELD(uint32_t, base + off, 0x10) = STR(0x5dbe58, " \nI");
    off = FIELD(int32_t, FIELD(uint32_t, base, 0x10), 4);
    FIELD(uint32_t, base + off, 0xc) = (uint32_t)(off - 0x5c);
    off = FIELD(int32_t, FIELD(uint32_t, base, 0x10), 4);
    {
        char *sub = base + off + 0x10;
        uint32_t vt = FIELD(uint32_t, sub, 0);
        CALL_THIS(FIELD(uint32_t, vt, 8), sub, 0);
    }

    obj = FIELD(uint32_t, base, 0x54);
    if (obj != 0) {
        uint32_t vt = FIELD(uint32_t, obj, 0);
        CALL_STD(FIELD(uint32_t, vt, 8), obj);
        FIELD(uint32_t, base, 0x54) = 0;
    }

    obj = FIELD(uint32_t, base, 0x30);
    if (obj != 0) {
        uint32_t vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 4), obj);
        FIELD(uint32_t, base, 0x30) = 0;
    }

    obj = FIELD(uint32_t, base, 0x50);
    if (obj != 0) {
        uint32_t vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), obj, 1);
        FIELD(uint32_t, base, 0x50) = 0;
    }

    FIELD(uint8_t, base, 0x17) = 0;
    FIELD(uint8_t, base, 0x16) = 0;

    cnt = GAME_VAR(uint32_t, 0x5f6d68) - 1;
    GAME_VAR(uint32_t, 0x5f6d68) = cnt;
    if (cnt == 0) {
        old = GAME_VAR(uint8_t, 0x5f6d60);
        GAME_VAR(uint8_t, 0x5f6d60) = 0;
        if (old == 0) {
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
        } else {
            uint32_t o = GAME_VAR(uint32_t, 0x5f6d64);
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
            if (o != 0) {
                uint32_t vt = FIELD(uint32_t, o, 0);
                CALL_THIS(FIELD(uint32_t, vt, 4), o, 1);
            }
        }
    }

    p = FIELD(uint32_t, base, 0x38);
    if (p != 0) {
        uint8_t *q = (uint8_t *)(p - 1);
        c = *q;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }

    FIELD(uint32_t, base, 0x38) = 0;
    FIELD(uint32_t, base, 0x3c) = 0;
    FIELD(uint32_t, base, 0x40) = 0;
    edi[0] = 0x5dbe40;
    if (edi[2] != 0) {
        if (edi[2] == (uint32_t)edi) {
            uint32_t o = edi[1];
            if (o != 0) {
                uint32_t vt = FIELD(uint32_t, o, 0);
                CALL_THIS(FIELD(uint32_t, vt, 0), o, 1);
            }
        } else {
            FIELD(uint32_t, edi[2], 0xc) = edi[3];
            FIELD(uint32_t, edi[3], 8) = edi[2];
        }
        edi[3] = 0;
        edi[2] = 0;
    }
    edi[1] = 0;
    edi[0] = 0x5da448;
    return CALL(Thread_Destroy, self);
}
